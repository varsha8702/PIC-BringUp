/* 
 * File:   spi.h
 * Author: Punith B
 *
 * Created on 23 May, 2025, 1:23 PM
 */

#ifndef SPI_H
#define SPI_H

#include "config.h"
#include <xc.h>
#include <stdint.h>

// SPI Mode definitions
#define SPI_MODE_0 0b00  // CPOL = 0, CPHA = 0
#define SPI_MODE_1 0b01  // CPOL = 0, CPHA = 1
#define SPI_MODE_2 0b10  // CPOL = 1, CPHA = 0
#define SPI_MODE_3 0b11  // CPOL = 1, CPHA = 1


// Macros to control LEDs connected to PORTD pins
#define LED_TRANSFER_START   LATDbits.LATD0  // Indicates SPI transfer start
#define LED_TRANSFER_DONE    LATDbits.LATD1  // Indicates SPI transfer end
#define LED_WRITE            LATDbits.LATD2  // Indicates write operation
#define LED_READ             LATDbits.LATD3  // Indicates read operation


// Chip Select pin control macros (example: RC0)
#define SPI_CS_TRIS TRISCbits.TRISC0
#define SPI_CS_LAT LATCbits.LATC0

void SPI_Init_Master(uint8_t mode, uint8_t clk_div);
uint8_t SPI_Transfer(uint8_t data);
void SPI_Write(uint8_t data);
uint8_t SPI_Read(void);
void SPI_LED_Init(void);

#endif


