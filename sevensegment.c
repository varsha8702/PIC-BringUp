/* 
 * File:   sevensehment.c
 * Author: Punith B
 *
 * Created on 07 May, 2025, 11:30 AM
 */

#include "config.h"
#include "sevensegment.h"


//LookUp table for Common Cathode
 const unsigned char seg_code[10] = {
    0b00111111, // 0
    0b00000110, // 1
    0b01011011, // 2
    0b01001111, // 3
    0b01100110, // 4
    0b01101101, // 5
    0b01111101, // 6
    0b00000111, // 7
    0b01111111, // 8
    0b01101111  // 9
};

// Initialize the 7-segment display (assuming common cathode display)
void SEG_Init(void) {
   DISP_DIR = OUT;  // Set PORTD as output for 7-segment control
   DISP_DIGIT = OUT;  // Set PORTE as output for digit selection
   PORT_E_CONFIG = CONFIG_DIO; // Configure PORTE as digital I/O
}

// Display the number on the 7-segment display
void SEG_DisplayNumber(unsigned char number) {
    unsigned char tens = number / 10;
    unsigned char ones = number % 10;

    for (unsigned int count = 0; count < 100; count++) {
    // Display tens digit
    DIS_ACT = SEG1_ONES_ENABLE;  // Activate first 7-segment (tens place)
    DIS_OUT = seg_code[tens];
    __delay_ms(5);  // Wait for a short period

    DIS_ACT=0x00;
    
    // Display ones digit
    DIS_ACT = SEG2_TENS_ENABLE;  // Activate second 7-segment (ones place)
    DIS_OUT = seg_code[ones];
    __delay_ms(5);  // Wait for a short period
    
    DIS_ACT=0x00;
}
}