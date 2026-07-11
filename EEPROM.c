/* 
 * File:   EEPROM.h
 * Author: Punith B
 *
 * Created on 27 June, 2025, 10:30 AM
 */

#include "config.h"
#include "EEPROM.h"

// Wait until I2C bus is idle (no pending operations)
void I2C_Wait(void) {
    while ((SSPCON2 & 0x1F) || (SSPSTATbits.R_nW)); // Wait for any ongoing operations to complete
}

// Initialize I2C module in Master mode at 100kHz
void I2C_Init(void) {
    SSPCON1 = SSPCON1_EN; // Enable SSP module in Master mode (I2C)
    SSPCON2 = SSPCON2_CLR; // Clear SSPCON2 control bits
    SSPADD = (_XTAL_FREQ / (4 * 100000)) - 1; // Set clock speed (100kHz)
    SSPSTAT = SSPSTAT_CLR; // Clear status register
    SCL_DIR = IN; // Set RC3 (SCL) as input (I2C uses open-drain)
    SDA_DIR = IN; // Set RC4 (SDA) as input
}

// Generate I2C Start Condition
void I2C_Start(void) {
    I2C_Wait();           // Wait until bus is idle
    SSPCON2bits.SEN = 1;  // Initiate Start condition
}

// Generate I2C Stop Condition
void I2C_Stop(void) {
    I2C_Wait();           // Wait until bus is idle
    SSPCON2bits.PEN = 1;  // Initiate Stop condition
}

// Write a single byte to I2C bus
void I2C_Write(uint8_t data) {
    I2C_Wait();           // Wait until bus is idle
    SSPBUF = data;        // Load data into SSPBUF to send
}

// Read a single byte from I2C bus and send NACK
uint8_t I2C_Read(void) {
    uint8_t temp;
    I2C_Wait();               // Wait until bus is idle
    SSPCON2bits.RCEN = 1;     // Enable receive mode
    while (!SSPSTATbits.BF);  // Wait until buffer is full
    temp = SSPBUF;            // Read received byte
    I2C_Wait();               
    SSPCON2bits.ACKDT = 1;    // NACK (no more data expected)
    SSPCON2bits.ACKEN = 1;    // Initiate ACK sequence
    return temp;              // Return received byte
}

// Write a byte to EEPROM at a specific address
void EEPROM_Write(uint8_t addr, uint8_t data) {
    I2C_Start();              // Start condition
    I2C_Write(EEPROM_ADDR);   // Send device address with write bit
    I2C_Write(addr);          // Send memory address
    I2C_Write(data);          // Send data byte
    I2C_Stop();               // Stop condition
    __delay_ms(10);           // Wait for EEPROM internal write cycle
}

// Read a byte from EEPROM from a specific address
uint8_t EEPROM_Read(uint8_t addr) {
    uint8_t data;
    I2C_Start();                // Start condition
    I2C_Write(EEPROM_ADDR);     // Send device address with write bit
    I2C_Write(addr);            // Send memory address
    I2C_Start();                // Repeated start for read operation
    I2C_Write(EEPROM_ADDR | 1); // Send device address with read bit
    data = I2C_Read();          // Read the byte
    I2C_Stop();                 // Stop condition
    return data;                // Return read value
}
