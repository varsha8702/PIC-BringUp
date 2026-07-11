/*
 * File:   servo.h
 * Author: Punith B
 *
 * Created on 5 July, 2025, 12:28 PM
 */

#include "config.h" 

// Minimum frequency threshold to determine prescaler usage
#define MINTHR              8000

// Resolution threshold for oscillator selection
#define RESOLUTION          488

// Internal oscillator frequency options (in Hz)
#define InternalOsc_8MHz    8000000
#define InternalOsc_4MHz    4000000
#define InternalOsc_2MHz    2000000
#define InternalOsc_1MHz    1000000
#define InternalOsc_500KHz  500000
#define InternalOsc_250KHz  250000
#define InternalOsc_125KHz  125000
#define InternalOsc_31KHz   31000

// Timer2 prescaler values
#define Timer2Prescale_1    1
#define Timer2Prescale_4    4
#define Timer2Prescale_16   16

// Initializes CCP1 module and sets RC2 as PWM output
void PWM_Init(void);

// Sets PWM period (PR2 value) based on desired frequency
int setPeriodTo(unsigned long FPWM);

// Sets PWM duty cycle (10-bit) using CCPR1L and CCP1CON
void SetDutyCycleTo(float Duty_cycle, int Period);
