/* 
 * File:   74HC595ShiftReg.h
 * Author: Punith B
 *
 * Created on 27 June, 2025, 10:30 AM
 */

#include "config.h"
#include "74HC595ShiftReg.h"

void system_init(void) {
    TRISB = 0x00;   // Set all PORTB pins as output
    PORTB = 0x00;
}


void clock(void) {
    CLK = 1;
    __delay_us(1);
    CLK = 0;
    __delay_us(1);
}
/*
 * This function will latch the data to output
 */
void latch_data(void) {
    LATCH = 1;
    __delay_us(1);
    LATCH = 0;
}
/*
 * This function sends one byte to the shift register
 */
void data_submit(unsigned char data) {
    for (int i = 0; i < 8; i++) {
        DATA = (data >> i) & 0x01;  // LSB first
        clock();
    }
    latch_data();
}
