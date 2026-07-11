
#include "16x2_LCD.h"

#define RS LATD0 // Register Select
#define RW LATD1// Read/Write
#define EN LATD2 // Enable
#define DATA LATD// data line


void LCD_Init(void) {
    __delay_ms(10);
    LCD_Command(0x02); // Initialize LCD in 4-bit mode
   // LCD_Command(0x38); // Set to 4-bit mode
    LCD_Command(0x28); // 2-line, 5x8 matrix
    LCD_Command(0x01); // Display ON, Cursor OFF
    LCD_Command(0x0C); // Increment cursor
    LCD_Command(0x06); // Clear display
    __delay_ms(2);     // Delay for LCD to initialize
}

void LCD_Command(unsigned char cmd) {
    DATA = (DATA & 0x0f) |(0xF0 & cmd); ; // Send higher nibble
    RS = 0;             // RS = 0 for command
    RW = 0;             // RW = 0 for write
    LCD_EnablePulse();

    DATA = (DATA & 0x0f) | (cmd<<4); // Send lower nibble
    LCD_EnablePulse();

    if (cmd <= 0x02) {
        __delay_ms(2); // Commands 0x01 and 0x02 need extra delay
    } else {
        __delay_ms(1);
    }
}

void LCD_Char(char data) {
    DATA = ((DATA & 0x0f) |(0xF0 & data)); // Send lower nibble
    RS = 1;             // RS = 1 for data
    RW = 0;             // RW = 0 for write
    LCD_EnablePulse();

    DATA = (DATA & 0x0f) | (data<<4); // Send lower nibble
    LCD_EnablePulse();
    __delay_ms(1);
}

void LCD_String(const char *str) {
    while (*str) {
        LCD_Char(*str++);
    }
}

void LCD_SetCursor(unsigned char row, unsigned char col) {
    unsigned char pos;
    if (row == 1) {
        pos = 0x80 + (col - 1); // First row
    } else if (row == 2) {
        pos = 0xC0 + (col - 1); // Second row
    }
    LCD_Command(pos);
}

void LCD_EnablePulse(void) {
    EN = 1;         // Enable high
    __delay_us(1);  // Enable pulse width
    EN = 0;  
    __delay_ms(1); // Enable low
}

