
#include "config.h"
#include "spi.h"

void SPI_Init_Master(uint8_t mode, uint8_t clk_div) {
    // Set SCK, SDI, SDO pins direction
    TRISCbits.TRISC3 = 0; // SCK - output
    TRISCbits.TRISC4 = 1; // SDI - input
    TRISCbits.TRISC5 = 0; // SDO - output
    SPI_CS_TRIS = 0;      // CS - output
    SPI_CS_LAT = 1;       // Set CS inactive

    // Clear SSPCON and SSPSTAT
    SSPCON1 = 0x00;
    SSPSTAT = 0x00;

    // SPI mode and polarity/phase
    switch (mode) {
        case SPI_MODE_0:
            SSPSTATbits.CKE = 1;
            SSPCON1bits.CKP = 0;
            break;
        case SPI_MODE_1:
            SSPSTATbits.CKE = 0;
            SSPCON1bits.CKP = 0;
            break;
        case SPI_MODE_2:
            SSPSTATbits.CKE = 1;
            SSPCON1bits.CKP = 1;
            break;
        case SPI_MODE_3:
            SSPSTATbits.CKE = 0;
            SSPCON1bits.CKP = 1;
            break;
    }
    
    // Clock rate (Fosc/clk_div)
    switch (clk_div) {
        case 4:  SSPCON1bits.SSPM = 0b0000; break;
        case 16: SSPCON1bits.SSPM = 0b0001; break;
        case 64: SSPCON1bits.SSPM = 0b0010; break;
        default: SSPCON1bits.SSPM = 0b0011; break; // Fosc/64 (default)
    }

    SSPCON1bits.SSPEN = 1; // Enable SPI
}

void SPI_LED_Init(void) {
    TRISD = 0x00;   // Set all PORTD as output
    LATD = 0x00;    // Clear all LEDs initially
}

uint8_t SPI_Transfer(uint8_t data) {
    LED_TRANSFER_START = 1;
    __delay_ms(200);              // LED on before transfer
    LED_TRANSFER_START = 0;

    SSPBUF = data;                // Load data to SPI buffer
    while (!PIR1bits.SSPIF);      // Wait for transfer complete
    PIR1bits.SSPIF = 0;           // Clear interrupt flag

    LED_TRANSFER_DONE = 1;
    __delay_ms(200);              // LED on after transfer
    LED_TRANSFER_DONE = 0;

    return SSPBUF;                // Return received byte
}

void SPI_Write(uint8_t data) {
     SPI_CS_LAT = 0;               // Activate slave
    LED_WRITE = 1;
    __delay_ms(200);              // LED for write
    LED_WRITE = 0;

    SPI_Transfer(data);           // Transfer byte

    __delay_us(10);
    SPI_CS_LAT = 1;               // Deactivate slave
}

uint8_t SPI_Read(void) {
     SPI_CS_LAT = 0;               // Activate slave
    LED_READ = 1;
    __delay_ms(200);              // LED for read
    LED_READ = 0;

    uint8_t data = SPI_Transfer(0xFF);  // Send dummy byte to read

    __delay_us(10);
    SPI_CS_LAT = 1;               // Deactivate slave

    return data;                  // Return received byte
}

