/**************************************************************************//**
 *   @file   command.c
 *   @brief  Implementation of AD9361 Command Driver.
 *   @author DBogdan (dragos.bogdan@analog.com)
 *******************************************************************************
 * Copyright 2013(c) Analog Devices, Inc.
 *
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *  - Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *  - Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 *  - Neither the name of Analog Devices, Inc. nor the names of its
 *    contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *  - The use of this software may or may not infringe the patent rights
 *    of one or more patent holders.  This license does not release you
 *    from the requirement that you obtain separate licenses from these
 *    patent holders to use this software.
 *  - Use of the software either in source or binary form, must be run
 *    on or directly connected to an Analog Devices Inc. component.
 *
 * THIS SOFTWARE IS PROVIDED BY ANALOG DEVICES "AS IS" AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, NON-INFRINGEMENT,
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL ANALOG DEVICES BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, INTELLECTUAL PROPERTY RIGHTS, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*******************************************************************************/

/******************************************************************************/
/***************************** Include Files **********************************/
/******************************************************************************/
#include "command.h"
#include "console.h"
#include "ad9361_api.h"
#include "dac_core.h"
#include "adc_core.h"
#include <xil_cache.h>
#include "config.h"
#include "parameters.h"
#include "platform.h"
#include "adc_core.h"
#include <xil_io.h>
#include <xil_printf.h>
#include "util.h"
#include "ad9361.h"
#include "pluto_gpio.h"
#include <math.h>
#include <xgpio.h>
#include "rssi_core.h"

/******************************************************************************/
/************************ Constants Definitions *******************************/
/******************************************************************************/

#define sdr_index 4
#define broadcast 0

int cmd_index = 10;   // default index


// Convert the numeric index to a string
#define STRINGIFY(x) #x
#define TOSTR(x)    STRINGIFY(x)

// Prefix macro: adds "index_" in front of the command name
#define _CMD(name) TOSTR(broadcast) "_" name
#define CMD(name) TOSTR(sdr_index) "_" name


command cmd_list[] = {
	{CMD("rssi?"),                 "get power value", " ", get_RSSI},
    {CMD("help?"),                 "Displays all available commands.", "", get_help},
    {CMD("register?"),             "Gets the specified register value.", "", get_register},
    {CMD("tx_lo_freq?"),           "Gets current TX LO frequency [MHz].", "", get_tx_lo_freq},
    {CMD("tx_lo_freq="),           "Sets the TX LO frequency [MHz].", "", set_tx_lo_freq},
    {CMD("tx_samp_freq?"),         "Gets current TX sampling frequency [Hz].", "", get_tx_samp_freq},
    {CMD("tx_samp_freq="),         "Sets the TX sampling frequency [Hz].", "", set_tx_samp_freq},
    {CMD("tx_rf_bandwidth?"),      "Gets current TX RF bandwidth [Hz].", "", get_tx_rf_bandwidth},
    {CMD("tx_rf_bandwidth="),      "Sets the TX RF bandwidth [Hz].", "", set_tx_rf_bandwidth},
    {CMD("tx1_attenuation?"),      "Gets current TX1 attenuation [mdB].", "", get_tx1_attenuation},
    {CMD("tx1_attenuation="),      "Sets the TX1 attenuation [mdB].", "", set_tx1_attenuation},
    {CMD("tx2_attenuation?"),      "Gets current TX2 attenuation [mdB].", "", get_tx2_attenuation},
    {CMD("tx2_attenuation="),      "Sets the TX2 attenuation [mdB].", "", set_tx2_attenuation},
    {CMD("tx_fir_en?"),            "Gets current TX FIR state.", "", get_tx_fir_en},
    {CMD("tx_fir_en="),            "Sets the TX FIR state.", "", set_tx_fir_en},
    {CMD("rx_lo_freq?"),           "Gets current RX LO frequency [MHz].", "", get_rx_lo_freq},
    {CMD("rx_lo_freq="),           "Sets the RX LO frequency [MHz].", "", set_rx_lo_freq},
    {CMD("rx_samp_freq?"),         "Gets current RX sampling frequency [Hz].", "", get_rx_samp_freq},
    {CMD("rx_samp_freq="),         "Sets the RX sampling frequency [Hz].", "", set_rx_samp_freq},
    {CMD("rx_rf_bandwidth?"),      "Gets current RX RF bandwidth [Hz].", "", get_rx_rf_bandwidth},
    {CMD("rx_rf_bandwidth="),      "Sets the RX RF bandwidth [Hz].", "", set_rx_rf_bandwidth},
    {CMD("rx1_gc_mode?"),          "Gets current RX1 GC mode.", "", get_rx1_gc_mode},
    {CMD("rx1_gc_mode="),          "Sets the RX1 GC mode.", "", set_rx1_gc_mode},
    {CMD("rx2_gc_mode?"),          "Gets current RX2 GC mode.", "", get_rx2_gc_mode},
    {CMD("rx2_gc_mode="),          "Sets the RX2 GC mode.", "", set_rx2_gc_mode},
    {CMD("rx1_rf_gain?"),          "Gets current RX1 RF gain.", "", get_rx1_rf_gain},
    {CMD("rx1_rf_gain="),          "Sets the RX1 RF gain.", "", set_rx1_rf_gain},
    {CMD("rx2_rf_gain?"),          "Gets current RX2 RF gain.", "", get_rx2_rf_gain},
    {CMD("rx2_rf_gain="),          "Sets the RX2 RF gain.", "", set_rx2_rf_gain},
    {CMD("rx_fir_en?"),            "Gets current RX FIR state.", "", get_rx_fir_en},
    {CMD("rx_fir_en="),            "Sets the RX FIR state.", "", set_rx_fir_en},
    {CMD("dds_tx1_tone1_freq?"),   "Gets current DDS TX1 Tone 1 frequency [Hz].", "", get_dds_tx1_tone1_freq},
    {CMD("dds_tx1_tone1_freq="),   "Sets the DDS TX1 Tone 1 frequency [Hz].", "", set_dds_tx1_tone1_freq},
    {CMD("dds_tx1_tone2_freq?"),   "Gets current DDS TX1 Tone 2 frequency [Hz].", "", get_dds_tx1_tone2_freq},
    {CMD("dds_tx1_tone2_freq="),   "Sets the DDS TX1 Tone 2 frequency [Hz].", "", set_dds_tx1_tone2_freq},
    {CMD("dds_tx1_tone1_phase?"),  "Gets current DDS TX1 Tone 1 phase [degrees].", "", get_dds_tx1_tone1_phase},
    {CMD("dds_tx1_tone1_phase="),  "Sets the DDS TX1 Tone 1 phase [degrees].", "", set_dds_tx1_tone1_phase},
    {CMD("dds_tx1_tone2_phase?"),  "Gets current DDS TX1 Tone 2 phase [degrees].", "", get_dds_tx1_tone2_phase},
    {CMD("dds_tx1_tone2_phase="),  "Sets the DDS TX1 Tone 2 phase [degrees].", "", set_dds_tx1_tone2_phase},
    {CMD("dds_tx1_tone1_scale?"),  "Gets current DDS TX1 Tone 1 scale.", "", get_dds_tx1_tone1_scale},
    {CMD("dds_tx1_tone1_scale="),  "Sets the DDS TX1 Tone 1 scale.", "", set_dds_tx1_tone1_scale},
    {CMD("dds_tx1_tone2_scale?"),  "Gets current DDS TX1 Tone 2 scale.", "", get_dds_tx1_tone2_scale},
    {CMD("dds_tx1_tone2_scale="),  "Sets the DDS TX1 Tone 2 scale.", "", set_dds_tx1_tone2_scale},
    {CMD("dds_tx2_tone1_freq?"),   "Gets current DDS TX2 Tone 1 frequency [Hz].", "", get_dds_tx2_tone1_freq},
    {CMD("dds_tx2_tone1_freq="),   "Sets the DDS TX2 Tone 1 frequency [Hz].", "", set_dds_tx2_tone1_freq},
    {CMD("dds_tx2_tone2_freq?"),   "Gets current DDS TX2 Tone 2 frequency [Hz].", "", get_dds_tx2_tone2_freq},
    {CMD("dds_tx2_tone2_freq="),   "Sets the DDS TX2 Tone 2 frequency [Hz].", "", set_dds_tx2_tone2_freq},
    {CMD("dds_tx2_tone1_phase?"),  "Gets current DDS TX2 Tone 1 phase [degrees].", "", get_dds_tx2_tone1_phase},
    {CMD("dds_tx2_tone1_phase="),  "Sets the DDS TX2 Tone 1 phase [degrees].", "", set_dds_tx2_tone1_phase},
    {CMD("dds_tx2_tone2_phase?"),  "Gets current DDS TX2 Tone 2 phase [degrees].", "", get_dds_tx2_tone2_phase},
    {CMD("dds_tx2_tone2_phase="),  "Sets the DDS TX2 Tone 2 phase [degrees].", "", set_dds_tx2_tone2_phase},
    {CMD("dds_tx2_tone1_scale?"),  "Gets current DDS TX2 Tone 1 scale.", "", get_dds_tx2_tone1_scale},
    {CMD("dds_tx2_tone1_scale="),  "Sets the DDS TX2 Tone 1 scale.", "", set_dds_tx2_tone1_scale},
    {CMD("dds_tx2_tone2_scale?"),  "Gets current DDS TX2 Tone 2 scale.", "", dds_tx2_tone2_scale},
    {CMD("dds_tx2_tone2_scale="),  "Sets the DDS TX2 Tone 2 scale.", "", set_dds_tx2_tone2_scale},
	{_CMD("rssi?"),                   "get power value", " ", get_RSSI},
	{_CMD("help?"),                 "Displays all available commands.", "", get_help},
	{_CMD("register?"),             "Gets the specified register value.", "", get_register},
	{_CMD("tx_lo_freq?"),           "Gets current TX LO frequency [MHz].", "", get_tx_lo_freq},
	{_CMD("tx_lo_freq="),           "Sets the TX LO frequency [MHz].", "", set_tx_lo_freq},
	{_CMD("tx_samp_freq?"),         "Gets current TX sampling frequency [Hz].", "", get_tx_samp_freq},
	{_CMD("tx_samp_freq="),         "Sets the TX sampling frequency [Hz].", "", set_tx_samp_freq},
	{_CMD("tx_rf_bandwidth?"),      "Gets current TX RF bandwidth [Hz].", "", get_tx_rf_bandwidth},
	{_CMD("tx_rf_bandwidth="),      "Sets the TX RF bandwidth [Hz].", "", set_tx_rf_bandwidth},
	{_CMD("tx1_attenuation?"),      "Gets current TX1 attenuation [mdB].", "", get_tx1_attenuation},
	{_CMD("tx1_attenuation="),      "Sets the TX1 attenuation [mdB].", "", set_tx1_attenuation},
	{_CMD("tx2_attenuation?"),      "Gets current TX2 attenuation [mdB].", "", get_tx2_attenuation},
	{_CMD("tx2_attenuation="),      "Sets the TX2 attenuation [mdB].", "", set_tx2_attenuation},
	{_CMD("tx_fir_en?"),            "Gets current TX FIR state.", "", get_tx_fir_en},
	{_CMD("tx_fir_en="),            "Sets the TX FIR state.", "", set_tx_fir_en},
	{_CMD("rx_lo_freq?"),           "Gets current RX LO frequency [MHz].", "", get_rx_lo_freq},
	{_CMD("rx_lo_freq="),           "Sets the RX LO frequency [MHz].", "", set_rx_lo_freq},
	{_CMD("rx_samp_freq?"),         "Gets current RX sampling frequency [Hz].", "", get_rx_samp_freq},
	{_CMD("rx_samp_freq="),         "Sets the RX sampling frequency [Hz].", "", set_rx_samp_freq},
	{_CMD("rx_rf_bandwidth?"),      "Gets current RX RF bandwidth [Hz].", "", get_rx_rf_bandwidth},
	{_CMD("rx_rf_bandwidth="),      "Sets the RX RF bandwidth [Hz].", "", set_rx_rf_bandwidth},
	{_CMD("rx1_gc_mode?"),          "Gets current RX1 GC mode.", "", get_rx1_gc_mode},
	{_CMD("rx1_gc_mode="),          "Sets the RX1 GC mode.", "", set_rx1_gc_mode},
	{_CMD("rx2_gc_mode?"),          "Gets current RX2 GC mode.", "", get_rx2_gc_mode},
	{_CMD("rx2_gc_mode="),          "Sets the RX2 GC mode.", "", set_rx2_gc_mode},
	{_CMD("rx1_rf_gain?"),          "Gets current RX1 RF gain.", "", get_rx1_rf_gain},
	{_CMD("rx1_rf_gain="),          "Sets the RX1 RF gain.", "", set_rx1_rf_gain},
	{_CMD("rx2_rf_gain?"),          "Gets current RX2 RF gain.", "", get_rx2_rf_gain},
	{_CMD("rx2_rf_gain="),          "Sets the RX2 RF gain.", "", set_rx2_rf_gain},
	{_CMD("rx_fir_en?"),            "Gets current RX FIR state.", "", get_rx_fir_en},
	{_CMD("rx_fir_en="),            "Sets the RX FIR state.", "", set_rx_fir_en},
	{_CMD("dds_tx1_tone1_freq?"),   "Gets current DDS TX1 Tone 1 frequency [Hz].", "", get_dds_tx1_tone1_freq},
	{_CMD("dds_tx1_tone1_freq="),   "Sets the DDS TX1 Tone 1 frequency [Hz].", "", set_dds_tx1_tone1_freq},
	{_CMD("dds_tx1_tone2_freq?"),   "Gets current DDS TX1 Tone 2 frequency [Hz].", "", get_dds_tx1_tone2_freq},
	{_CMD("dds_tx1_tone2_freq="),   "Sets the DDS TX1 Tone 2 frequency [Hz].", "", set_dds_tx1_tone2_freq},
	{_CMD("dds_tx1_tone1_phase?"),  "Gets current DDS TX1 Tone 1 phase [degrees].", "", get_dds_tx1_tone1_phase},
	{_CMD("dds_tx1_tone1_phase="),  "Sets the DDS TX1 Tone 1 phase [degrees].", "", set_dds_tx1_tone1_phase},
	{_CMD("dds_tx1_tone2_phase?"),  "Gets current DDS TX1 Tone 2 phase [degrees].", "", get_dds_tx1_tone2_phase},
	{_CMD("dds_tx1_tone2_phase="),  "Sets the DDS TX1 Tone 2 phase [degrees].", "", set_dds_tx1_tone2_phase},
	{_CMD("dds_tx1_tone1_scale?"),  "Gets current DDS TX1 Tone 1 scale.", "", get_dds_tx1_tone1_scale},
	{_CMD("dds_tx1_tone1_scale="),  "Sets the DDS TX1 Tone 1 scale.", "", set_dds_tx1_tone1_scale},
	{_CMD("dds_tx1_tone2_scale?"),  "Gets current DDS TX1 Tone 2 scale.", "", get_dds_tx1_tone2_scale},
	{_CMD("dds_tx1_tone2_scale="),  "Sets the DDS TX1 Tone 2 scale.", "", set_dds_tx1_tone2_scale},
	{_CMD("dds_tx2_tone1_freq?"),   "Gets current DDS TX2 Tone 1 frequency [Hz].", "", get_dds_tx2_tone1_freq},
	{_CMD("dds_tx2_tone1_freq="),   "Sets the DDS TX2 Tone 1 frequency [Hz].", "", set_dds_tx2_tone1_freq},
	{_CMD("dds_tx2_tone2_freq?"),   "Gets current DDS TX2 Tone 2 frequency [Hz].", "", get_dds_tx2_tone2_freq},
	{_CMD("dds_tx2_tone2_freq="),   "Sets the DDS TX2 Tone 2 frequency [Hz].", "", set_dds_tx2_tone2_freq},
	{_CMD("dds_tx2_tone1_phase?"),  "Gets current DDS TX2 Tone 1 phase [degrees].", "", get_dds_tx2_tone1_phase},
	{_CMD("dds_tx2_tone1_phase="),  "Sets the DDS TX2 Tone 1 phase [degrees].", "", set_dds_tx2_tone1_phase},
	{_CMD("dds_tx2_tone2_phase?"),  "Gets current DDS TX2 Tone 2 phase [degrees].", "", get_dds_tx2_tone2_phase},
	{_CMD("dds_tx2_tone2_phase="),  "Sets the DDS TX2 Tone 2 phase [degrees].", "", set_dds_tx2_tone2_phase},
	{_CMD("dds_tx2_tone1_scale?"),  "Gets current DDS TX2 Tone 1 scale.", "", get_dds_tx2_tone1_scale},
	{_CMD("dds_tx2_tone1_scale="),  "Sets the DDS TX2 Tone 1 scale.", "", set_dds_tx2_tone1_scale},
	{_CMD("dds_tx2_tone2_scale?"),  "Gets current DDS TX2 Tone 2 scale.", "", dds_tx2_tone2_scale},
	{_CMD("dds_tx2_tone2_scale="),  "Sets the DDS TX2 Tone 2 scale.", "", set_dds_tx2_tone2_scale}

};

//command cmd_list[] = {
//	{"help?", "Displays all available commands.", "", get_help},
//	{"register?", "Gets the specified register value.", "", get_register},
//	{"tx_lo_freq?", "Gets current TX LO frequency [MHz].", "", get_tx_lo_freq},
//	{"tx_lo_freq=", "Sets the TX LO frequency [MHz].", "", set_tx_lo_freq},
//	{"tx_samp_freq?", "Gets current TX sampling frequency [Hz].", "", get_tx_samp_freq},
//	{"tx_samp_freq=", "Sets the TX sampling frequency [Hz].", "", set_tx_samp_freq},
//	{"tx_rf_bandwidth?", "Gets current TX RF bandwidth [Hz].", "", get_tx_rf_bandwidth},
//	{"tx_rf_bandwidth=", "Sets the TX RF bandwidth [Hz].", "", set_tx_rf_bandwidth},
//	{"tx1_attenuation?", "Gets current TX1 attenuation [mdB].", "", get_tx1_attenuation},
//	{"tx1_attenuation=", "Sets the TX1 attenuation [mdB].", "", set_tx1_attenuation},
//	{"tx2_attenuation?", "Gets current TX2 attenuation [mdB].", "", get_tx2_attenuation},
//	{"tx2_attenuation=", "Sets the TX2 attenuation [mdB].", "", set_tx2_attenuation},
//	{"tx_fir_en?", "Gets current TX FIR state.", "", get_tx_fir_en},
//	{"tx_fir_en=", "Sets the TX FIR state.", "", set_tx_fir_en},
//	{"rx_lo_freq?", "Gets current RX LO frequency [MHz].", "", get_rx_lo_freq},
//	{"rx_lo_freq=", "Sets the RX LO frequency [MHz].", "", set_rx_lo_freq},
//	{"rx_samp_freq?", "Gets current RX sampling frequency [Hz].", "", get_rx_samp_freq},
//	{"rx_samp_freq=", "Sets the RX sampling frequency [Hz].", "", set_rx_samp_freq},
//	{"rx_rf_bandwidth?", "Gets current RX RF bandwidth [Hz].", "", get_rx_rf_bandwidth},
//	{"rx_rf_bandwidth=", "Sets the RX RF bandwidth [Hz].", "", set_rx_rf_bandwidth},
//	{"rx1_gc_mode?", "Gets current RX1 GC mode.", "", get_rx1_gc_mode},
//	{"rx1_gc_mode=", "Sets the RX1 GC mode.", "", set_rx1_gc_mode},
//	{"rx2_gc_mode?", "Gets current RX2 GC mode.", "", get_rx2_gc_mode},
//	{"rx2_gc_mode=", "Sets the RX2 GC mode.", "", set_rx2_gc_mode},
//	{"rx1_rf_gain?", "Gets current RX1 RF gain.", "", get_rx1_rf_gain},
//	{"rx1_rf_gain=", "Sets the RX1 RF gain.", "", set_rx1_rf_gain},
//	{"rx2_rf_gain?", "Gets current RX2 RF gain.", "", get_rx2_rf_gain},
//	{"rx2_rf_gain=", "Sets the RX2 RF gain.", "", set_rx2_rf_gain},
//	{"rx_fir_en?", "Gets current RX FIR state.", "", get_rx_fir_en},
//	{"rx_fir_en=", "Sets the RX FIR state.", "", set_rx_fir_en},
//	{"dds_tx1_tone1_freq?", "Gets current DDS TX1 Tone 1 frequency [Hz].", "", get_dds_tx1_tone1_freq},
//	{"dds_tx1_tone1_freq=", "Sets the DDS TX1 Tone 1 frequency [Hz].", "", set_dds_tx1_tone1_freq},
//	{"dds_tx1_tone2_freq?", "Gets current DDS TX1 Tone 2 frequency [Hz].", "", get_dds_tx1_tone2_freq},
//	{"dds_tx1_tone2_freq=", "Sets the DDS TX1 Tone 2 frequency [Hz].", "", set_dds_tx1_tone2_freq},
//	{"dds_tx1_tone1_phase?", "Gets current DDS TX1 Tone 1 phase [degrees].", "", get_dds_tx1_tone1_phase},
//	{"dds_tx1_tone1_phase=", "Sets the DDS TX1 Tone 1 phase [degrees].", "", set_dds_tx1_tone1_phase},
//	{"dds_tx1_tone2_phase?", "Gets current DDS TX1 Tone 2 phase [degrees].", "", get_dds_tx1_tone2_phase},
//	{"dds_tx1_tone2_phase=", "Sets the DDS TX1 Tone 2 phase [degrees].", "", set_dds_tx1_tone2_phase},
//	{"dds_tx1_tone1_scale?", "Gets current DDS TX1 Tone 1 scale.", "", get_dds_tx1_tone1_scale},
//	{"dds_tx1_tone1_scale=", "Sets the DDS TX1 Tone 1 scale.", "", set_dds_tx1_tone1_scale},
//	{"dds_tx1_tone2_scale?", "Gets current DDS TX1 Tone 2 scale.", "", get_dds_tx1_tone2_scale},
//	{"dds_tx1_tone2_scale=", "Sets the DDS TX1 Tone 2 scale.", "", set_dds_tx1_tone2_scale},
//	{"dds_tx2_tone1_freq?", "Gets current DDS TX2 Tone 1 frequency [Hz].", "", get_dds_tx2_tone1_freq},
//	{"dds_tx2_tone1_freq=", "Sets the DDS TX2 Tone 1 frequency [Hz].", "", set_dds_tx2_tone1_freq},
//	{"dds_tx2_tone2_freq?", "Gets current DDS TX2 Tone 2 frequency [Hz].", "", get_dds_tx2_tone2_freq},
//	{"dds_tx2_tone2_freq=", "Sets the DDS TX2 Tone 2 frequency [Hz].", "", set_dds_tx2_tone2_freq},
//	{"dds_tx2_tone1_phase?", "Gets current DDS TX2 Tone 1 phase [degrees].", "", get_dds_tx2_tone1_phase},
//	{"dds_tx2_tone1_phase=", "Sets the DDS TX2 Tone 1 phase [degrees].", "", set_dds_tx2_tone1_phase},
//	{"dds_tx2_tone2_phase?", "Gets current DDS TX2 Tone 2 phase [degrees].", "", get_dds_tx2_tone2_phase},
//	{"dds_tx2_tone2_phase=", "Sets the DDS TX2 Tone 2 phase [degrees].", "", set_dds_tx2_tone2_phase},
//	{"dds_tx2_tone1_scale?", "Gets current DDS TX2 Tone 1 scale.", "", get_dds_tx2_tone1_scale},
//	{"dds_tx2_tone1_scale=", "Sets the DDS TX2 Tone 1 scale.", "", set_dds_tx2_tone1_scale},
//	{"dds_tx2_tone2_scale?", "Gets current DDS TX2 Tone 2 scale.", "", dds_tx2_tone2_scale},
//	{"dds_tx2_tone2_scale=", "Sets the DDS TX2 Tone 2 scale.", "", set_dds_tx2_tone2_scale},
//	{"rssi?", "get power value", " " ,get_RSSI}
//
//};
const char cmd_no = (sizeof(cmd_list) / sizeof(command));

/******************************************************************************/
/************************ Variables Definitions *******************************/
/******************************************************************************/
extern struct dds_state dds_st;
extern struct ad9361_rf_phy *ad9361_phy;
extern XGpio gpio;
uint32_t  RSSI( );


/**************************************************************************//***
 * @brief Show the invalid parameter message.
 *
 * @return None.
*******************************************************************************/
void show_invalid_param_message(unsigned char cmd_no)
{
	xil_printf("Invalid parameter!\n");
	xil_printf("%s  - %s\n", (char*)cmd_list[cmd_no].name, (char*)cmd_list[cmd_no].description);
	xil_printf("Example: %s\n", (char*)cmd_list[cmd_no].example);
}

/**************************************************************************//***
 * @brief Displays all available commands.
 *
 * @return None.
*******************************************************************************/
void get_help(double* param, char param_no) // "help?" command
{
	unsigned char display_cmd;

	xil_printf("Available commands:\n");
	for(display_cmd = 0; display_cmd < cmd_no; display_cmd++)
	{
		xil_printf("%s  - %s\n", (char*)cmd_list[display_cmd].name,
								  (char*)cmd_list[display_cmd].description);
	}
}

/**************************************************************************//***
 * @brief Displays all available commands.
 *
 * @return None.
*******************************************************************************/
void get_register(double* param, char param_no) // "register?" command
{
	uint16_t reg_addr;
	uint8_t reg_val;
	struct spi_device spi;

	if(param_no >= 1)
	{
		spi.id_no = 0;
		reg_addr = param[0];
		reg_val = ad9361_spi_read(&spi, reg_addr);
		if(cmd_index!=0)
		  xil_printf("register[0x%x]=0x%x\n", reg_addr, reg_val);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current TX LO frequency [MHz].
 *
 * @return None.
*******************************************************************************/
void get_tx_lo_freq(double* param, char param_no) // "tx_lo_freq?" command
{
	uint64_t lo_freq_hz;

	ad9361_get_tx_lo_freq(ad9361_phy, &lo_freq_hz);
	lo_freq_hz /= 1000000;
	if(cmd_index!=0)
		xil_printf("%d_tx_lo_freq=%d\n",sdr_index, (uint32_t)lo_freq_hz);
}

/**************************************************************************//***
 * @brief Sets the TX LO frequency [MHz].
 *
 * @return None.
*******************************************************************************/
void set_tx_lo_freq(double* param, char param_no) // "tx_lo_freq=" command
{
	uint64_t lo_freq_hz;

	if(param_no >= 1)
	{
		lo_freq_hz = param[0];
		lo_freq_hz *= 1000000;
		ad9361_set_tx_lo_freq(ad9361_phy, lo_freq_hz);
		lo_freq_hz /= 1000000;
		if(cmd_index!=0)
			xil_printf("%d_tx_lo_freq=%d\n", sdr_index, (uint32_t)lo_freq_hz);
	}
}

/**************************************************************************//***
 * @brief Gets current sampling frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void get_tx_samp_freq(double* param, char param_no) // "tx_samp_freq?" command
{
	uint32_t sampling_freq_hz;

	ad9361_get_tx_sampling_freq(ad9361_phy, &sampling_freq_hz);
	if(cmd_index!=0)
		xil_printf("%d_tx_samp_freq=%d\n", sdr_index, sampling_freq_hz);
}

/**************************************************************************//***
 * @brief Sets the sampling frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void set_tx_samp_freq(double* param, char param_no) // "tx_samp_freq=" command
{
	uint32_t sampling_freq_hz;

	if(param_no >= 1)
	{
		sampling_freq_hz = (uint32_t)param[0];
		ad9361_set_tx_sampling_freq(ad9361_phy, sampling_freq_hz);
		ad9361_get_tx_sampling_freq(ad9361_phy, &sampling_freq_hz);
		dds_update(ad9361_phy);
		if(cmd_index!=0)
			xil_printf("%d_tx_samp_freq=%d\n", sdr_index, sampling_freq_hz);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current TX RF bandwidth [Hz].
 *
 * @return None.
*******************************************************************************/
void get_tx_rf_bandwidth(double* param, char param_no) // "tx_rf_bandwidth?" command
{
	uint32_t bandwidth_hz;

	ad9361_get_tx_rf_bandwidth(ad9361_phy, &bandwidth_hz);
	if(cmd_index!=0)
		xil_printf("%d_tx_rf_bandwidth=%d\n", sdr_index, bandwidth_hz);
}

/**************************************************************************//***
 * @brief Sets the TX RF bandwidth [Hz].
 *
 * @return None.
*******************************************************************************/
void set_tx_rf_bandwidth(double* param, char param_no) // "tx_rf_bandwidth=" command
{
	uint32_t bandwidth_hz;

	if(param_no >= 1)
	{
		bandwidth_hz = param[0];
		ad9361_set_tx_rf_bandwidth(ad9361_phy, bandwidth_hz);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current TX1 attenuation [mdB].
 *
 * @return None.
*******************************************************************************/
void get_tx1_attenuation(double* param, char param_no) // "tx1_attenuation?" command
{
	uint32_t attenuation_mdb;

	ad9361_get_tx_attenuation(ad9361_phy, 0, &attenuation_mdb);
	if(cmd_index!=0)
	   xil_printf("%d_tx1_attenuation=%d\n", sdr_index, attenuation_mdb);
}

/**************************************************************************//***
 * @brief Sets the TX1 attenuation [mdB].
 *
 * @return None.
*******************************************************************************/
void set_tx1_attenuation(double* param, char param_no) // "tx1_attenuation=" command
{
	uint32_t attenuation_mdb;

	if(param_no >= 1)
	{
		attenuation_mdb = param[0];
		ad9361_set_tx_attenuation(ad9361_phy, 0, attenuation_mdb);
		if(cmd_index!=0)
		   xil_printf("%d_tx1_attenuation=%d\n", sdr_index, attenuation_mdb);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current TX2 attenuation [mdB].
 *
 * @return None.
*******************************************************************************/
void get_tx2_attenuation(double* param, char param_no) // "tx1_attenuation?" command
{
	uint32_t attenuation_mdb;

	ad9361_get_tx_attenuation(ad9361_phy, 1, &attenuation_mdb);
	if(cmd_index!=0)
	  xil_printf("%d_tx2_attenuation=%d\n", sdr_index, attenuation_mdb);
}

/**************************************************************************//***
 * @brief Sets the TX2 attenuation [mdB].
 *
 * @return None.
*******************************************************************************/
void set_tx2_attenuation(double* param, char param_no) // "tx1_attenuation=" command
{
	uint32_t attenuation_mdb;

	if(param_no >= 1)
	{
		attenuation_mdb = param[0];
		ad9361_set_tx_attenuation(ad9361_phy, 1, attenuation_mdb);
		if(cmd_index!=0)
		  xil_printf("%d_tx2_attenuation=%d\n", sdr_index, attenuation_mdb);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current TX FIR state.
 *
 * @return None.
*******************************************************************************/
void get_tx_fir_en(double* param, char param_no) // "tx_fir_en?" command
{
	uint8_t en_dis;

	ad9361_get_tx_fir_en_dis(ad9361_phy, &en_dis);
	if(cmd_index!=0)
	  xil_printf("%d_tx_fir_en=%d\n", sdr_index, en_dis);
}

/**************************************************************************//***
 * @brief Sets the TX FIR state.
 *
 * @return None.
*******************************************************************************/
void set_tx_fir_en(double* param, char param_no) // "tx_fir_en=" command
{
	uint8_t en_dis;

	if(param_no >= 1)
	{
		en_dis = param[0];
		ad9361_set_tx_fir_en_dis(ad9361_phy, en_dis);
		if(cmd_index!=0)
		  xil_printf("%d_tx_fir_en=%d\n", sdr_index, en_dis);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current RX LO frequency [MHz].
 *
 * @return None.
*******************************************************************************/
void get_rx_lo_freq(double* param, char param_no) // "rx_lo_freq?" command
{
	uint64_t lo_freq_hz;

	ad9361_get_rx_lo_freq(ad9361_phy, &lo_freq_hz);
	lo_freq_hz /= 1000000;
	if(cmd_index!=0)
	  xil_printf("%d_rx_lo_freq=%d\n", sdr_index, (uint32_t)lo_freq_hz);
}

/**************************************************************************//***
 * @brief Sets the RX LO frequency [MHz].
 *
 * @return None.
*******************************************************************************/
void set_rx_lo_freq(double* param, char param_no) // "rx_lo_freq=" command
{
	uint64_t lo_freq_hz;

	if(param_no >= 1)
	{
		lo_freq_hz = param[0];
		lo_freq_hz *= 1000000;
		ad9361_set_rx_lo_freq(ad9361_phy, lo_freq_hz);
		lo_freq_hz /= 1000000;
		if(cmd_index!=0)
		  xil_printf("%d_rx_lo_freq=%d\n", sdr_index, (uint32_t)lo_freq_hz);
	}
}

/**************************************************************************//***
 * @brief Gets current RX sampling frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void get_rx_samp_freq(double* param, char param_no) // "rx_samp_freq?" command
{
	uint32_t sampling_freq_hz;

	ad9361_get_rx_sampling_freq(ad9361_phy, &sampling_freq_hz);
	if(cmd_index!=0)
	  xil_printf("%d_rx_samp_freq=%d\n", sdr_index, sampling_freq_hz);
}

/**************************************************************************//***
 * @brief Sets the RX sampling frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void set_rx_samp_freq(double* param, char param_no) // "rx_samp_freq=" command
{
	uint32_t sampling_freq_hz;

	if(param_no >= 1)
	{
		sampling_freq_hz = (uint32_t)param[0];
		ad9361_set_rx_sampling_freq(ad9361_phy, sampling_freq_hz);
		ad9361_get_rx_sampling_freq(ad9361_phy, &sampling_freq_hz);
		dds_update(ad9361_phy);
		if(cmd_index!=0)
		  xil_printf("%d_rx_samp_freq=%d\n", sdr_index, sampling_freq_hz);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current RX RF bandwidth [Hz].
 *
 * @return None.
*******************************************************************************/
void get_rx_rf_bandwidth(double* param, char param_no) // "rx_rf_bandwidth?" command
{
	uint32_t bandwidth_hz;

	ad9361_get_rx_rf_bandwidth(ad9361_phy, &bandwidth_hz);
	if(cmd_index!=0)
	  xil_printf("%d_rx_rf_bandwidth=%d\n", sdr_index, bandwidth_hz);
}

/**************************************************************************//***
 * @brief Sets the RX RF bandwidth [Hz].
 *
 * @return None.
*******************************************************************************/
void set_rx_rf_bandwidth(double* param, char param_no) // "rx_rf_bandwidth=" command
{
	uint32_t bandwidth_hz;

	if(param_no >= 1)
	{
		bandwidth_hz = param[0];
		ad9361_set_rx_rf_bandwidth(ad9361_phy, bandwidth_hz);
		if(cmd_index!=0)
		  xil_printf("%d_rx_rf_bandwidth=%d\n", sdr_index, bandwidth_hz);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current RX1 GC mode.
 *
 * @return None.
*******************************************************************************/
void get_rx1_gc_mode(double* param, char param_no) // "rx1_gc_mode?" command
{
	uint8_t gc_mode;

	ad9361_get_rx_gain_control_mode(ad9361_phy, 0, &gc_mode);
	if(cmd_index!=0)
	  xil_printf("%d_rx1_gc_mode=%d\n", sdr_index, gc_mode);
}

/**************************************************************************//***
 * @brief Sets the RX1 GC mode.
 *
 * @return None.
*******************************************************************************/
void set_rx1_gc_mode(double* param, char param_no) // "rx1_gc_mode=" command
{
	uint8_t gc_mode;

	if(param_no >= 1)
	{
		gc_mode = param[0];
		ad9361_set_rx_gain_control_mode(ad9361_phy, 0, gc_mode);
		if(cmd_index!=0)
		  xil_printf("%d_rx1_gc_mode=%d\n", sdr_index, gc_mode);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current RX2 GC mode.
 *
 * @return None.
*******************************************************************************/
void get_rx2_gc_mode(double* param, char param_no) // "rx2_gc_mode?" command
{
	uint8_t gc_mode;

	ad9361_get_rx_gain_control_mode(ad9361_phy, 1, &gc_mode);
	if(cmd_index!=0)
	  xil_printf("%d_rx2_gc_mode=%d\n", sdr_index, gc_mode);
}

/**************************************************************************//***
 * @brief Sets the RX2 GC mode.
 *
 * @return None.
*******************************************************************************/
void set_rx2_gc_mode(double* param, char param_no) // "rx2_gc_mode=" command
{
	uint8_t gc_mode;

	if(param_no >= 1)
	{
		gc_mode = param[0];
		ad9361_set_rx_gain_control_mode(ad9361_phy, 1, gc_mode);
		if(cmd_index!=0)
		  xil_printf("%d_rx2_gc_mode=%d\n", sdr_index, gc_mode);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current RX1 RF gain.
 *
 * @return None.
*******************************************************************************/
void get_rx1_rf_gain(double* param, char param_no) // "rx1_rf_gain?" command
{
	int32_t gain_db;

	ad9361_get_rx_rf_gain (ad9361_phy, 0, &gain_db);
	if(cmd_index!=0)
	   xil_printf("%d_rx1_rf_gain=%d\n", sdr_index, gain_db);
}

/**************************************************************************//***
 * @brief Sets the RX1 RF gain.
 *
 * @return None.
*******************************************************************************/
void set_rx1_rf_gain(double* param, char param_no) // "rx1_rf_gain=" command
{
	int32_t gain_db;

	if(param_no >= 1)
	{
		gain_db = param[0];
		ad9361_set_rx_rf_gain (ad9361_phy, 0, gain_db);
		if(cmd_index!=0)
		  xil_printf("%d_rx1_rf_gain=%d\n", sdr_index, gain_db);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current RX2 RF gain.
 *
 * @return None.
*******************************************************************************/
void get_rx2_rf_gain(double* param, char param_no) // "rx2_rf_gain?" command
{
	int32_t gain_db;

	ad9361_get_rx_rf_gain (ad9361_phy, 1, &gain_db);
	if(cmd_index!=0)
	  xil_printf("%d_rx2_rf_gain=%d\n", sdr_index, gain_db);
}

/**************************************************************************//***
 * @brief Sets the RX2 RF gain.
 *
 * @return None.
*******************************************************************************/
void set_rx2_rf_gain(double* param, char param_no) // "rx2_rf_gain=" command
{
	int32_t gain_db;

	if(param_no >= 1)
	{
		gain_db = param[0];
		ad9361_set_rx_rf_gain (ad9361_phy, 1, gain_db);
		if(cmd_index!=0)
		  xil_printf("%d_rx2_rf_gain=%d\n", sdr_index, gain_db);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current RX FIR state.
 *
 * @return None.
*******************************************************************************/
void get_rx_fir_en(double* param, char param_no) // "rx_fir_en?" command
{
	uint8_t en_dis;

	ad9361_get_rx_fir_en_dis(ad9361_phy, &en_dis);
	if(cmd_index!=0)
	  xil_printf("%d_rx_fir_en=%d\n", sdr_index, en_dis);
}

/**************************************************************************//***
 * @brief Sets the RX FIR state.
 *
 * @return None.
*******************************************************************************/
void set_rx_fir_en(double* param, char param_no) // "rx_fir_en=" command
{
	uint8_t en_dis;

	if(param_no >= 1)
	{
		en_dis = param[0];
		ad9361_set_rx_fir_en_dis(ad9361_phy, en_dis);
		if(cmd_index!=0)
		  xil_printf("%d_rx_fir_en=%d\n", sdr_index, en_dis);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX1 Tone 1 frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void get_dds_tx1_tone1_freq(double* param, char param_no)	// dds_tx1_tone1_freq?
{
	uint32_t freq = dds_st.cached_freq[DDS_CHAN_TX1_I_F1];
	if(cmd_index!=0)
	  xil_printf("%d_dds_tx1_tone1_freq=%d\n", sdr_index, freq);
}

/**************************************************************************//***
 * @brief Sets the DDS TX1 Tone 1 frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void set_dds_tx1_tone1_freq(double* param, char param_no)	// dds_tx1_tone1_freq=
{
	uint32_t freq = (uint32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_frequency(ad9361_phy, DDS_CHAN_TX1_I_F1, freq);
		dds_set_frequency(ad9361_phy, DDS_CHAN_TX1_Q_F1, freq);
		if(cmd_index!=0)
		  xil_printf("%d_dds_tx1_tone1_freq=%d\n", sdr_index, freq);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX1 Tone 2 frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void get_dds_tx1_tone2_freq(double* param, char param_no)	// dds_tx1_tone2_freq?
{
	uint32_t freq = dds_st.cached_freq[DDS_CHAN_TX1_I_F2];
	if(cmd_index!=0)
	  xil_printf("%d_dds_tx1_tone2_freq=%d\n", sdr_index, freq);
}

/**************************************************************************//***
 * @brief Sets the DDS TX1 Tone 2 frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void set_dds_tx1_tone2_freq(double* param, char param_no)	// dds_tx1_tone2_freq=
{
	uint32_t freq = (uint32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_frequency(ad9361_phy, DDS_CHAN_TX1_I_F2, freq);
		dds_set_frequency(ad9361_phy, DDS_CHAN_TX1_Q_F2, freq);
		if(cmd_index!=0)
		   xil_printf("%d_dds_tx1_tone2_freq=%d\n", sdr_index, freq);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX1 Tone 1 phase [degrees].
 *
 * @return None.
*******************************************************************************/
void get_dds_tx1_tone1_phase(double* param, char param_no)	// dds_tx1_tone1_phase?
{
	uint32_t phase = dds_st.cached_phase[DDS_CHAN_TX1_I_F1];

	phase /= 1000;
	if(cmd_index!=0)
	  xil_printf("%d_dds_tx1_tone1_phase=%d\n", sdr_index, phase);
}

/**************************************************************************//***
 * @brief Sets the DDS TX1 Tone 1 phase [degrees].
 *
 * @return None.
*******************************************************************************/
void set_dds_tx1_tone1_phase(double* param, char param_no)	// dds_tx1_tone1_phase=
{
	int32_t phase = (uint32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_phase(ad9361_phy, DDS_CHAN_TX1_I_F1, (uint32_t)(phase * 1000));
		if ((phase - 90) < 0)
			phase += 360;
		dds_set_phase(ad9361_phy, DDS_CHAN_TX1_Q_F1, (uint32_t)((phase - 90) * 1000));
		phase = dds_st.cached_phase[DDS_CHAN_TX1_I_F1] / 1000;
		if(cmd_index!=0)
		  xil_printf("%d_dds_tx1_tone1_phase=%d\n", sdr_index, phase);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX1 Tone 2 phase [degrees].
 *
 * @return None.
*******************************************************************************/
void get_dds_tx1_tone2_phase(double* param, char param_no)	// dds_tx1_tone2_phase?
{
	uint32_t phase = dds_st.cached_phase[DDS_CHAN_TX1_I_F2];

	phase /= 1000;
	if(cmd_index!=0)
	  xil_printf("%d_dds_tx1_tone2_phase=%d\n", sdr_index, phase);
}

/**************************************************************************//***
 * @brief Sets the DDS TX1 Tone 2 phase [degrees].
 *
 * @return None.
*******************************************************************************/
void set_dds_tx1_tone2_phase(double* param, char param_no)	// dds_tx1_tone2_phase=
{
	int32_t phase = (uint32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_phase(ad9361_phy, DDS_CHAN_TX1_I_F2, (uint32_t)(phase * 1000));
		if ((phase - 90) < 0)
			phase += 360;
		dds_set_phase(ad9361_phy, DDS_CHAN_TX1_Q_F2, (uint32_t)((phase - 90) * 1000));
		phase = dds_st.cached_phase[DDS_CHAN_TX1_I_F2] / 1000;
		if(cmd_index!=0)
		  xil_printf("%d_dds_tx1_tone2_phase=%d\n", sdr_index, phase);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX1 Tone 1 scale.
 *
 * @return None.
*******************************************************************************/
void get_dds_tx1_tone1_scale(double* param, char param_no)	// dds_tx1_tone1_scale?
{
	int32_t scale = dds_st.cached_scale[DDS_CHAN_TX1_I_F1];
	if(cmd_index!=0)
	  xil_printf("%d_dds_tx1_tone1_scale=%d\n", sdr_index, scale);
}

/**************************************************************************//***
 * @brief Sets the DDS TX1 Tone 1 scale.
 *
 * @return None.
*******************************************************************************/
void set_dds_tx1_tone1_scale(double* param, char param_no)	// dds_tx1_tone1_scale=
{
	int32_t scale = (int32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_scale(ad9361_phy, DDS_CHAN_TX1_I_F1, scale);
		dds_set_scale(ad9361_phy, DDS_CHAN_TX1_Q_F1, scale);
		scale = dds_st.cached_scale[DDS_CHAN_TX1_I_F1];
		if(cmd_index!=0)
		  xil_printf("%d_dds_tx1_tone1_scale=%d\n", sdr_index, scale);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX1 Tone 2 scale.
 *
 * @return None.
*******************************************************************************/
void get_dds_tx1_tone2_scale(double* param, char param_no)	// dds_tx1_tone2_scale?
{
	int32_t scale = dds_st.cached_scale[DDS_CHAN_TX1_I_F2];

	if(cmd_index!=0)
	  xil_printf("%d_dds_tx1_tone2_scale=%d\n", sdr_index, scale);
}

/**************************************************************************//***
 * @brief Sets the DDS TX1 Tone 2 scale.
 *
 * @return None.
*******************************************************************************/
void set_dds_tx1_tone2_scale(double* param, char param_no)	// dds_tx1_tone2_scale=
{
	int32_t scale = (int32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_scale(ad9361_phy, DDS_CHAN_TX1_I_F2, scale);
		dds_set_scale(ad9361_phy, DDS_CHAN_TX1_Q_F2, scale);
		scale = dds_st.cached_scale[DDS_CHAN_TX1_I_F2];
		if(cmd_index!=0)
		   xil_printf("%d_dds_tx1_tone2_scale=%d\n", sdr_index, scale);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX2 Tone 1 frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void get_dds_tx2_tone1_freq(double* param, char param_no)	// dds_tx2_tone1_freq?
{
	uint32_t freq = dds_st.cached_freq[DDS_CHAN_TX2_I_F1];
	if(cmd_index!=0)
	  xil_printf("%d_dds_tx2_tone1_freq=%d\n", sdr_index, freq);
}

/**************************************************************************//***
 * @brief Sets the DDS TX2 Tone 1 frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void set_dds_tx2_tone1_freq(double* param, char param_no)	// dds_tx2_tone1_freq=
{
	uint32_t freq = (uint32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_frequency(ad9361_phy, DDS_CHAN_TX2_I_F1, freq);
		dds_set_frequency(ad9361_phy, DDS_CHAN_TX2_Q_F1, freq);
		if(cmd_index!=0)
		  xil_printf("%d_dds_tx2_tone1_freq=%d\n", sdr_index, freq);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX2 Tone 2 frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void get_dds_tx2_tone2_freq(double* param, char param_no)	// dds_tx2_tone2_freq?
{
	uint32_t freq = dds_st.cached_freq[DDS_CHAN_TX2_I_F2];
	if(cmd_index!=0)
	  xil_printf("%d_dds_tx2_tone2_freq=%d\n", sdr_index, freq);
}

/**************************************************************************//***
 * @brief Sets the DDS TX2 Tone 2 frequency [Hz].
 *
 * @return None.
*******************************************************************************/
void set_dds_tx2_tone2_freq(double* param, char param_no)	// dds_tx2_tone2_freq=
{
	uint32_t freq = (uint32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_frequency(ad9361_phy, DDS_CHAN_TX2_I_F2, freq);
		dds_set_frequency(ad9361_phy, DDS_CHAN_TX2_Q_F2, freq);
		if(cmd_index!=0)
		  xil_printf("%d_dds_tx2_tone2_freq=%d\n", sdr_index, freq);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX2 Tone 1 phase [degrees].
 *
 * @return None.
*******************************************************************************/
void get_dds_tx2_tone1_phase(double* param, char param_no)	// dds_tx2_tone1_phase?
{
	uint32_t phase = dds_st.cached_phase[DDS_CHAN_TX2_I_F1];

	phase /= 1000;
	if(cmd_index!=0)
		xil_printf("%d_dds_tx2_tone1_phase=%d\n", sdr_index, phase);
}

/**************************************************************************//***
 * @brief Sets the DDS TX2 Tone 1 phase [degrees].
 *
 * @return None.
*******************************************************************************/
void set_dds_tx2_tone1_phase(double* param, char param_no)	// dds_tx2_tone1_phase=
{
	int32_t phase = (uint32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_phase(ad9361_phy, DDS_CHAN_TX2_I_F1, (uint32_t)(phase * 1000));
		if ((phase - 90) < 0)
			phase += 360;
		dds_set_phase(ad9361_phy, DDS_CHAN_TX2_Q_F1, (uint32_t)((phase - 90) * 1000));
		phase = dds_st.cached_phase[DDS_CHAN_TX2_I_F1] / 1000;
		if(cmd_index!=0)
			xil_printf("%d_dds_tx2_tone1_phase=%d\n", sdr_index, phase);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX2 Tone 2 phase [degrees].
 *
 * @return None.
*******************************************************************************/
void get_dds_tx2_tone2_phase(double* param, char param_no)	// dds_tx2_tone2_phase?
{
	uint32_t phase = dds_st.cached_phase[DDS_CHAN_TX2_I_F2];

	phase /= 1000;
	if(cmd_index!=0)
		xil_printf("%d_dds_tx2_f2_phase=%d\n", sdr_index, phase);
}

/**************************************************************************//***
 * @brief Sets the DDS TX2 Tone 2 phase [degrees].
 *
 * @return None.
*******************************************************************************/
void set_dds_tx2_tone2_phase(double* param, char param_no)	// dds_tx2_tone2_phase=
{
	int32_t phase = (uint32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_phase(ad9361_phy, DDS_CHAN_TX2_I_F2, (uint32_t)(phase * 1000));
		if ((phase - 90) < 0)
			phase += 360;
		dds_set_phase(ad9361_phy, DDS_CHAN_TX2_Q_F2, (uint32_t)((phase - 90) * 1000));
		phase = dds_st.cached_phase[DDS_CHAN_TX2_I_F2] / 1000;
		if(cmd_index!=0)
			xil_printf("%d_dds_tx2_tone2_phase=%d\n", sdr_index, phase);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX2 Tone 1 scale.
 *
 * @return None.
*******************************************************************************/
void get_dds_tx2_tone1_scale(double* param, char param_no)	// dds_tx2_tone1_scale?
{
	int32_t scale = dds_st.cached_scale[DDS_CHAN_TX2_I_F1];
	if(cmd_index!=0)
	  xil_printf("%d_dds_tx2_tone1_scale=%d\n", sdr_index, scale);
}

/**************************************************************************//***
 * @brief Sets the DDS TX2 Tone 1 scale.
 *
 * @return None.
*******************************************************************************/
void set_dds_tx2_tone1_scale(double* param, char param_no)	// dds_tx2_tone1_scale=
{
	int32_t scale = (int32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_scale(ad9361_phy, DDS_CHAN_TX2_I_F1, scale);
		dds_set_scale(ad9361_phy, DDS_CHAN_TX2_Q_F1, scale);
		scale = dds_st.cached_scale[DDS_CHAN_TX2_I_F1];
		if(cmd_index!=0)
		  xil_printf("%d_dds_tx2_tone1_scale=%d\n", sdr_index, scale);
	}
	else
		show_invalid_param_message(1);
}

/**************************************************************************//***
 * @brief Gets current DDS TX2 Tone 2 scale.
 *
 * @return None.
*******************************************************************************/
void dds_tx2_tone2_scale(double* param, char param_no)	// dds_tx2_tone2_scale?
{
	int32_t scale = dds_st.cached_scale[DDS_CHAN_TX2_I_F2];
	if(cmd_index!=0)
	  xil_printf("%d_dds_tx2_tone2_scale=%d\n", sdr_index, scale);
}

/**************************************************************************//***
 * @brief Sets the DDS TX2 Tone 2 scale.
 *
 * @return None.
*******************************************************************************/
void set_dds_tx2_tone2_scale(double* param, char param_no)	// dds_tx2_tone2_scale=
{
	int32_t scale = (int32_t)param[0];

	if(param_no >= 1)
	{
		dds_set_scale(ad9361_phy, DDS_CHAN_TX2_I_F2, scale);
		dds_set_scale(ad9361_phy, DDS_CHAN_TX2_Q_F2, scale);
		scale = dds_st.cached_scale[DDS_CHAN_TX2_I_F2];
		if(cmd_index!=0)
		  xil_printf("%d_dds_tx2_tone2_scale=%d\n", sdr_index, scale);
	}
	else
		show_invalid_param_message(1);
}

/*
void get_RSSI(double* param, char param_no)
{
    adc_init(ad9361_phy);
    //uint32_t adc_data[CAPTURE_SIZE];
	uint16_t index;
	uint32_t data;
	uint32_t pwr=0;
	int16_t Q1;
	int16_t I1;
    Xil_DCacheInvalidateRange(ADC_DDR_BASEADDR, ad9361_phy->pdata->rx2tx2 ? CAPTURE_SIZE * 8 : CAPTURE_SIZE * 4);
    adc_capture(CAPTURE_SIZE, ADC_DDR_BASEADDR);
	for (index = 0; index < CAPTURE_SIZE; index += ad9361_phy->pdata->rx2tx2 ? 1 : 2)
	   {
			data = Xil_In32(ADC_DDR_BASEADDR +index * 4);
	       // adc_data[index]=data;
	        Q1 = data & 0xFFFF;
	        I1 = (data >> 16) & 0xFFFF;
	        uint32_t I = I1 * I1 ;
	        uint32_t Q = Q1 * Q1 ;
	        pwr += ( I + Q ) ;
	    }
	xil_printf("RSSI=%d \n", pwr);

}

*/
/*

void get_RSSI(double* param, char param_no)
{
	uint32_t data;
	uint32_t pwr=0;
	uint32_t max=0;
	uint32_t sum=0;

	uint16_t max_index;
	int16_t Q1;
	int16_t I1;
	uint32_t I ,Q;


	uint32_t *sampling_freq_hz=malloc(sizeof(uint32_t));
	ad9361_get_rx_sampling_freq (ad9361_phy , sampling_freq_hz);

	uint32_t window_l=(*sampling_freq_hz) * Width/1000000;

	uint16_t j_len = SAMPLES - (2 * window_l);
	 //
	uint16_t j_add = 2 * window_l;
	 //
	Xil_DCacheInvalidateRange(ADC_DDR_BASEADDR, ad9361_phy->pdata->rx2tx2 ? SAMPLES * 8 : SAMPLES * 4);
	//
	adc_capture(SAMPLES, ADC_DDR_BASEADDR);
	//
	for(uint16_t j = 0; j < j_len ; j += j_add)
	    {
		    pwr = 0;
		    //
		    uint16_t k_len = j + window_l;
		    //

		    uint32_t *adc_ptr = (uint32_t *)(ADC_DDR_BASEADDR + j * 4);
		    //
	        // Process burst window

	        for (uint16_t k = 0; k < window_l; ++k)
		    //for (uint16_t k = j; k < k_len; k+= ad9361_phy->pdata->rx2tx2 ? 1 : 2)
		       {
		        data = adc_ptr[k];
		    	data = Xil_In32(ADC_DDR_BASEADDR +k * 4);
		         // adc_data[index]=data;
		         Q1 = data & 0xFFFF;
		         I1 = (data >> 16) & 0xFFFF;
		         I = I1 * I1 ;
		         Q = Q1 * Q1 ;
		         data = adc_ptr[k];
		         Q1 = data & 0xFFFF;
		         I1 = (data >> 16) & 0xFFFF;
		         I = (uint32_t)I1 * (uint32_t)I1;
		         Q = (uint32_t)Q1 * (uint32_t)Q1;

		       }
		     //
		   if(pwr > max)
		       max = pwr;
	        //
		 }

	sum =max/window_l;

	xil_printf("rssi=%d \n", sum);

}

	struct rf_rssi *rssi= malloc(sizeof( struct rf_rssi));
	uint32_t rs=ad9361_read_rssi (ad9361_phy , rssi);
	xil_printf("symbol=%d \n", rssi->symbol);
	xil_printf("preamble = %d \n", rssi->preamble);
	xil_printf("rs = %d \n", rs);*/
/*
	// Variable to store the received signal strength (RSSI)
	uint32_t pow=0;

	// State flag to control the loop
	uint8_t state=1;

	// Variable to store the current RX RF gain in dB
	int32_t gain_db;

	// Get the initial RX RF gain value
    ad9361_get_rx_rf_gain (ad9361_phy, 0, &gain_db);

	while(state > 0)
	{
	    pow=RSSI();
		if(pow > 3500000)
		{
		    gain_db--;
			if(gain_db < 0)
			{
			   gain_db=0;
			   state=0;

			}

		    ad9361_set_rx_rf_gain (ad9361_phy, 0, gain_db);

		}
		else if(pow < 100000)
		{
			gain_db++;
			if(gain_db > 62)
			{
			   gain_db=63;
			   state=0;


			}
	        ad9361_set_rx_rf_gain (ad9361_phy, 0, gain_db);
		}
		else
		{
			state=0;
		}

	}


pow=RSSI();
xil_printf("pow=%d \n", pow);
xil_printf("gain_db=%d \n", gain_db);




}


*/
/*
uint32_t simple_log(double x) {
    if (x <= 0.0) {
        // Handle invalid input (log is undefined for non-positive numbers)
        // Since uint32_t cannot represent negative numbers, return a sentinel value
        // that indicates an error, e.g., 0xFFFFFFFF or a specific error code.
        return 0xFFFFFFFF; // ULONG_MAX is a common error indicator for unsigned types
    }

    // --- (The approximation algorithm is the same as before) ---
    double result = 0.0;
    int power_of_2 = 0;

    // Normalize x so it's between 0.5 and 1.0
    while (x > 1.0) {
        x /= 2.0;
        power_of_2++;
    }
    while (x < 0.5) {
        x *= 2.0;
        power_of_2--;
    }

    double estimate = 0.0;
    double term = (x - 1) / (x + 1);
    double term_squared = term * term;
    double current_term = term;

    for (int i = 1; i < 20; i += 2) {
        estimate += current_term / i;
        current_term *= term_squared;
    }

    result = 2.0 * estimate;
    // Log(2) constant
    result += power_of_2 * 0.69314718056;
    // --- (End of approximation) ---

    // Convert the double result to a uint32_t
    // Note: This conversion truncates the fractional part (e.g., 5.9 becomes 5).
    // If the result is negative, it should not be cast to uint32_t as it will wrap around
    // to a very large positive number (unless you want that behavior as an error indicator).

    if (result < 0) {
       return 0; // Or handle negative results as appropriate for your application
    }

    return (uint32_t)result;
}

*/
void get_RSSI_old(double* param, char param_no)
{
	//set pio
    //XGpio_DiscreteWrite(&gpio, LED_CHANNEL, 1);
	uint32_t data;
	uint64_t  pwr=0;
	uint64_t  max=0;
	uint32_t  sum=0;

	int16_t Q1;
	int16_t I1;
	uint32_t I , Q;

	uint32_t sampling_freq_hz=10; //MHZ
    //
	uint32_t window_l= sampling_freq_hz * Width;
	//
	uint16_t j_len = SAMPLES - (2 * window_l);
	 //
	uint16_t j_add = 2 * window_l;
	 //

	//DMA writes data to ADC_DDR_BASEADDR
	adc_capture(SAMPLES, ADC_DDR_BASEADDR);
	//
	// Ensures cache doesn't have stale data for that address range
	Xil_DCacheInvalidateRange(ADC_DDR_BASEADDR, ad9361_phy->pdata->rx2tx2 ? SAMPLES * 8 : SAMPLES * 4);
	//
    // Fast burst window processing
	for(uint16_t j = 0; j < j_len ; j += j_add)
	    {
		    pwr = 0;
		    //
		    uint32_t *adc_ptr = (uint32_t *)(ADC_DDR_BASEADDR + j * 4);
		    //
	        // Process burst window
		    //
	        for (uint16_t k = 0; k < window_l; ++k)
		       {
					data = adc_ptr[k];
					//
					// Extract I and Q samples (signed 16-bit)
					I1 = (int16_t)((data >> 16) & 0xFFFF);  // Cast to signed
					//
					Q1 = (int16_t)(data & 0xFFFF);          // Cast to signed
					//
					I = (uint32_t)(I1 * I1);
					//
					Q = (uint32_t)(Q1 * Q1);
					//
			        pwr +=( I + Q ) ;
		       }
		     //
		   if(pwr > max)
		   {
			   max = pwr;
			   //max_index = j;
		   }
	       //
		 }
	sum =(uint32_t)(max/window_l);


	if(cmd_index!=0)
	   xil_printf("%d_rssi=%d \n", sdr_index, sum);



//// In your initialization sequence:
//// Enable sliding average mode with 256 samples (N=8)
////rssi_setup(XPAR_AXI_RSSI_0_BASEADDR, 1, 1, 10);
//	//set pio
//	rssi_disable(XPAR_AXI_RSSI_0_BASEADDR);
//	mdelay(1);
//	xil_printf("stat=%d \n", Xil_In32(XPAR_AXI_RSSI_0_BASEADDR + REG_RSSI_STAT));
//
//	rssi_enable(XPAR_AXI_RSSI_0_BASEADDR);
//
//	XGpio_DiscreteWrite(&gpio, LED_CHANNEL, 1);
//	// To read the current RSSI value:
//	mdelay(10);
//	uint32_t current_rssi = rssi_read_result(XPAR_AXI_RSSI_0_BASEADDR);
//	//uint32_t current_rssi = rssi_read(XPAR_AXI_RSSI_0_BASEADDR);
//    //while (!rssi_is_data_ready(XPAR_AXI_RSSI_0_BASEADDR));
//	// Wait for data with 100 ms timeout (assuming 100,000 us)
//	    if (rssi_wait_for_data_us(XPAR_AXI_RSSI_0_BASEADDR, 100000) == 0) {
//	    	uint32_t rssi_value = rssi_read_result(XPAR_AXI_RSSI_0_BASEADDR);
//	        xil_printf("RSSI = %d dBm\n", rssi_value);
//	    } else {
//	        xil_printf("ERROR: RSSI data not ready within timeout\n");
//	    }
//	xil_printf("%d_rssi=%d \n", sdr_index, current_rssi);
//		//xil_printf("rssi=%f \n", sum);
//	xil_printf("stat=%d \n", Xil_In32(XPAR_AXI_RSSI_0_BASEADDR + REG_RSSI_STAT));
//
//	xil_printf("ctrl=%d \n", Xil_In32(XPAR_AXI_RSSI_0_BASEADDR + RSSI_REG_CTRL));
//
//
//	//clear pio
//    XGpio_DiscreteWrite(&gpio, LED_CHANNEL, 0);

    //
}






void get_RSSI(double* param, char param_no)
{
	    //rssi ip disable
	 //   rssi_disable(XPAR_AXI_RSSI_0_BASEADDR);
	    //set pio
		XGpio_DiscreteWrite(&gpio, LED_CHANNEL, 1);
		//rssi ip enable
		//rssi_enable(XPAR_AXI_RSSI_0_BASEADDR);
	//	delay_us(1);

		// To read the current RSSI value:
		// Wait for data with 100 ms timeout (assuming 10,000 us)
		uint32_t rssi_value =0;
		uint32_t sum=0;
		uint8_t count=0;

		for(uint8_t i=0 ; i < 7 ; i++)
			{
				if (rssi_wait_for_data_us(XPAR_AXI_RSSI_0_BASEADDR, 1000) == 0)
					{
						rssi_value = rssi_read_result(XPAR_AXI_RSSI_0_BASEADDR);
						count++;
					}
				else
					{
						rssi_value =0;
					}
				//xil_printf("rssi=%d  count %d \r\n", rssi_value ,count);
				//xil_printf("%d_rssi=%d \n", sdr_index, rssi_value);

				sum+=rssi_value;
				//xil_printf("sum=%d count %d \r\n", sum , count);


			}
		sum=(uint32_t)(sum/count);

		if(cmd_index!=0)
		   xil_printf("%d_rssi=%d \n", sdr_index, sum);

		//clear pio
	    XGpio_DiscreteWrite(&gpio, LED_CHANNEL, 0);

}






uint32_t  RSSI( )
{
	//adc_init(ad9361_phy);
		uint32_t data;
		uint32_t pwr=0;
		uint32_t max=0;
		uint32_t sum=0;
		int16_t Q1;
		int16_t I1;
		uint32_t I ,Q;

		uint32_t *sampling_freq_hz=malloc(sizeof(uint32_t));
		ad9361_get_rx_sampling_freq (ad9361_phy , sampling_freq_hz);

		uint32_t window_l=(*sampling_freq_hz) * Width/1000000;

		uint16_t j_len = SAMPLES - (2 * window_l);
		 //
		uint16_t j_add = 2 * window_l;
		 //
		Xil_DCacheInvalidateRange(ADC_DDR_BASEADDR, ad9361_phy->pdata->rx2tx2 ? SAMPLES * 8 : SAMPLES * 4);
		//
		adc_capture(SAMPLES, ADC_DDR_BASEADDR);
		//
		for(uint16_t j = 0; j < j_len ; j += j_add)
		    {
			    pwr = 0;
			    //
			    uint16_t k_len = j + window_l;
			    //
			    for (uint16_t k = j; k < k_len; k+= ad9361_phy->pdata->rx2tx2 ? 1 : 2)
			       {
			         data = Xil_In32(ADC_DDR_BASEADDR +k * 4);
			         // adc_data[index]=data;
			         Q1 = data & 0xFFFF;
			         I1 = (data >> 16) & 0xFFFF;
			         I = I1 * I1 ;
			         Q = Q1 * Q1 ;
			         pwr += ( I + Q ) ;
			       }
			     //
			   if(pwr > max)
			       max = pwr;
		        //
			 }

		sum =max/window_l;

		return sum ;
}

