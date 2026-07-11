/* 
 * File:   EEPROM.h
 * Author: Punith B
 *
 * Created on 27 June, 2025, 10:30 AM
 */


#include "config.h"


#define EEPROM_ADDR 0xA0

#define SSPCON1_EN 0x28   // Enable SSP module in Master mode (I2C)
#define SSPCON2_CLR 0x00
#define SSPSTAT_CLR 0x00

#define SCL_DIR TRISCbits.TRISC3
#define SDA_DIR TRISCbits.TRISC4

#define IN 0x01
#define OUT 0x00

void I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_Write(uint8_t data);
uint8_t I2C_Read(void);
void EEPROM_Write(uint8_t addr, uint8_t data);
uint8_t EEPROM_Read(uint8_t addr);
