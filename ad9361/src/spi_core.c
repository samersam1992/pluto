/***************************************************************************//**
 *   @file   spi_core.c
 *   @brief  Implementation of SPI Core Driver using Xilinx SPI PS driver.
 *   @author Your Name
********************************************************************************
 * Copyright 2023(c) Your Company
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
 *  - Neither the name of Your Company nor the names of its
 *    contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
*******************************************************************************/

/******************************************************************************/
/***************************** Include Files **********************************/
/******************************************************************************/
#include "spi_core.h"
#include "xspi.h"
#include "xparameters.h"
#include <stdio.h>

/******************************************************************************/
/************************ Variables Definitions *******************************/
/******************************************************************************/
static XSpi SpiInstance;
static u8 SendBuffer[SPI_MAX_TRANSFER_SIZE];
static u8 RecvBuffer[SPI_MAX_TRANSFER_SIZE];

/******************************************************************************/
/************************ Functions Definitions *******************************/
/******************************************************************************/

/**
 * @brief Initialize the SPI controller.
 * @param device_id - The device ID of the SPI controller.
 * @param spi_options - SPI configuration options.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_Init(uint32_t device_id, spi_options_t *spi_options)
{
    XSpi_Config *ConfigPtr;
    int Status;

    /* Initialize the SPI driver */
    ConfigPtr = XSpi_LookupConfig(device_id);
    if (ConfigPtr == NULL) {
        return -1;
    }

    Status = XSpi_CfgInitialize(&SpiInstance, ConfigPtr, ConfigPtr->BaseAddress);
    if (Status != XST_SUCCESS) {
        return -1;
    }

    /* Set the SPI device as a master and in manual slave select mode */
    Status = XSpi_SetOptions(&SpiInstance, XSP_MASTER_OPTION | XSP_MANUAL_SSELECT_OPTION);
    if (Status != XST_SUCCESS) {
        return -1;
    }

    /* Configure clock phase and polarity if specified */
    if (spi_options != NULL) {
        u32 options = XSpi_GetOptions(&SpiInstance);

        if (spi_options->cpha)
            options |= XSP_CLK_PHASE_1_OPTION;
        else
            options &= ~XSP_CLK_PHASE_1_OPTION;

        if (spi_options->cpol)
            options |= XSP_CLK_ACTIVE_LOW_OPTION;
        else
            options &= ~XSP_CLK_ACTIVE_LOW_OPTION;

        Status = XSpi_SetOptions(&SpiInstance, options);
        if (Status != XST_SUCCESS) {
            return -1;
        }
    }

    /* Start the SPI driver so that the device is enabled */
    XSpi_Start(&SpiInstance);

    /* Disable Global Interrupt to use polled mode operation */
    XSpi_IntrGlobalDisable(&SpiInstance);

    return 0;
}

/**
 * @brief Free the resources allocated by SPI_Init().
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_Deinit(void)
{
    XSpi_Stop(&SpiInstance);
    return 0;
}

/**
 * @brief Write and read data to/from SPI.
 * @param data - The buffer with the data to be sent.
 * @param bytes_number - Number of bytes to read and write.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_TransferData(uint8_t *data, uint8_t bytes_number)
{
    int Status;

    if (bytes_number > SPI_MAX_TRANSFER_SIZE) {
        return -1;
    }

    /* Copy data to send buffer */
    for (int i = 0; i < bytes_number; i++) {
        SendBuffer[i] = data[i];
    }

    /* Assert the slave select line */
    XSpi_SetSlaveSelect(&SpiInstance, 1);

    /* Transfer data in polled mode */
    Status = XSpi_Transfer(&SpiInstance, SendBuffer, RecvBuffer, bytes_number);

    /* Deassert the slave select line */
    XSpi_SetSlaveSelect(&SpiInstance, 0);

    if (Status != XST_SUCCESS) {
        return -1;
    }

    /* Copy received data back to the data buffer */
    for (int i = 0; i < bytes_number; i++) {
        data[i] = RecvBuffer[i];
    }

    return 0;
}

/**
 * @brief Write data to SPI.
 * @param data - The buffer with the data to be sent.
 * @param bytes_number - Number of bytes to write.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_Write(uint8_t *data, uint8_t bytes_number)
{
    int Status;

    if (bytes_number > SPI_MAX_TRANSFER_SIZE) {
        return -1;
    }

    /* Copy data to send buffer */
    for (int i = 0; i < bytes_number; i++) {
        SendBuffer[i] = data[i];
    }

    /* Assert the slave select line */
    XSpi_SetSlaveSelect(&SpiInstance, 1);

    /* Send data in polled mode */
    Status = XSpi_Transfer(&SpiInstance, SendBuffer, NULL, bytes_number);

    /* Deassert the slave select line */
    XSpi_SetSlaveSelect(&SpiInstance, 0);

    if (Status != XST_SUCCESS) {
        return -1;
    }

    return 0;
}

/**
 * @brief Read data from SPI.
 * @param data - The buffer where to store the read data.
 * @param bytes_number - Number of bytes to read.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_Read(uint8_t *data, uint8_t bytes_number)
{
    int Status;

    if (bytes_number > SPI_MAX_TRANSFER_SIZE) {
        return -1;
    }

    /* Clear send buffer */
    for (int i = 0; i < bytes_number; i++) {
        SendBuffer[i] = 0;
    }

    /* Assert the slave select line */
    XSpi_SetSlaveSelect(&SpiInstance, 1);

    /* Read data in polled mode */
    Status = XSpi_Transfer(&SpiInstance, SendBuffer, RecvBuffer, bytes_number);

    /* Deassert the slave select line */
    XSpi_SetSlaveSelect(&SpiInstance, 0);

    if (Status != XST_SUCCESS) {
        return -1;
    }

    /* Copy received data to the data buffer */
    for (int i = 0; i < bytes_number; i++) {
        data[i] = RecvBuffer[i];
    }

    return 0;
}

/**
 * @brief Write and read data to/from SPI using multiple slave selects.
 * @param slave_select - The slave select line to be used.
 * @param data - The buffer with the data to be sent.
 * @param bytes_number - Number of bytes to read and write.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_TransferDataMultiSS(uint8_t slave_select, uint8_t *data, uint8_t bytes_number)
{
    int Status;

    if (bytes_number > SPI_MAX_TRANSFER_SIZE) {
        return -1;
    }

    /* Copy data to send buffer */
    for (int i = 0; i < bytes_number; i++) {
        SendBuffer[i] = data[i];
    }

    /* Assert the specified slave select line */
    XSpi_SetSlaveSelect(&SpiInstance, slave_select);

    /* Transfer data in polled mode */
    Status = XSpi_Transfer(&SpiInstance, SendBuffer, RecvBuffer, bytes_number);

    /* Deassert the slave select line */
    XSpi_SetSlaveSelect(&SpiInstance, 0);

    if (Status != XST_SUCCESS) {
        return -1;
    }

    /* Copy received data back to the data buffer */
    for (int i = 0; i < bytes_number; i++) {
        data[i] = RecvBuffer[i];
    }

    return 0;
}

/**
 * @brief Set SPI clock frequency.
 * @param freq_hz - The desired frequency in Hz.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_SetClockFreq(uint32_t freq_hz)
{
    /* Note: Xilinx SPI PS driver doesn't provide a direct method to set clock frequency.
     * The clock frequency is typically set through hardware configuration.
     * This function is provided for API completeness.
     */
    return 0;
}
