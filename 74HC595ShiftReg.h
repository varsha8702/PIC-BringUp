/* 
 * File:   74HC595ShiftReg.h
 * Author: Punith B
 *
 * Created on 27 June, 2025, 10:30 AM
 */

#include "config.h"

// Define control pins
#define DATA PORTBbits.RB0
#define LATCH PORTBbits.RB1
#define CLK PORTBbits.RB2

extern void system_init(void);
extern void clock(void);
extern void data_submit(unsigned char data);
extern void latch_data(void);