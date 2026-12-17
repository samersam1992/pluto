/***************************************************************************//**
 *   @file   spi_core.h
 *   @brief  Header file of SPI Core Driver using Xilinx SPI PS driver.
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

#ifndef SPI_CORE_H_
#define SPI_CORE_H_

/******************************************************************************/
/***************************** Include Files **********************************/
/******************************************************************************/
#include <stdint.h>

/******************************************************************************/
/********************** Macros and Constants Definitions **********************/
/******************************************************************************/
#define SPI_MAX_TRANSFER_SIZE 256

/******************************************************************************/
/*************************** Types Declarations *******************************/
/******************************************************************************/
typedef struct {
    uint8_t cpha;    /* Clock phase (0 or 1) */
    uint8_t cpol;    /* Clock polarity (0 or 1) */
} spi_options_t;

/******************************************************************************/
/************************ Functions Declarations ******************************/
/******************************************************************************/

/**
 * @brief Initialize the SPI controller.
 * @param device_id - The device ID of the SPI controller.
 * @param spi_options - SPI configuration options.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_Init(uint32_t device_id, spi_options_t *spi_options);

/**
 * @brief Free the resources allocated by SPI_Init().
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_Deinit(void);

/**
 * @brief Write and read data to/from SPI.
 * @param data - The buffer with the data to be sent.
 * @param bytes_number - Number of bytes to read and write.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_TransferData(uint8_t *data, uint8_t bytes_number);

/**
 * @brief Write data to SPI.
 * @param data - The buffer with the data to be sent.
 * @param bytes_number - Number of bytes to write.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_Write(uint8_t *data, uint8_t bytes_number);

/**
 * @brief Read data from SPI.
 * @param data - The buffer where to store the read data.
 * @param bytes_number - Number of bytes to read.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_Read(uint8_t *data, uint8_t bytes_number);

/**
 * @brief Write and read data to/from SPI using multiple slave selects.
 * @param slave_select - The slave select line to be used.
 * @param data - The buffer with the data to be sent.
 * @param bytes_number - Number of bytes to read and write.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_TransferDataMultiSS(uint8_t slave_select, uint8_t *data, uint8_t bytes_number);

/**
 * @brief Set SPI clock frequency.
 * @param freq_hz - The desired frequency in Hz.
 * @return 0 in case of success, negative error code otherwise.
 */
int32_t SPI_SetClockFreq(uint32_t freq_hz);

#endif /* SPI_CORE_H_ */
