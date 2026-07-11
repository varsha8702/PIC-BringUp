/*
 * File:   servo.c
 * Author: Punith B
 *
 * Created on 5 July, 2025, 12:28 PM
 */

#include "config.h"

#include <math.h>
#include "servo.h"

// Initializes CCP1 module for PWM output
void PWM_Init(void)
{
    TRISCbits.TRISC2 = 0;     // Set RC2 (CCP1 pin) as output for PWM
    CCP1CON = 0x0C;           // Configure CCP1 in PWM mode (PWM mode, single output)
}

// Sets the PWM period (PR2) based on desired frequency FPWM
int setPeriodTo(unsigned long FPWM)
{
    int clockSelectBits, TimerPrescaleBits;
    int TimerPrescaleValue;
    float period;
    unsigned long FOSC, _resolution = RESOLUTION;

    // Choose Timer2 prescaler based on the desired frequency
    if (FPWM < MINTHR) {
        TimerPrescaleBits = 2;                // Prescaler = 16
        TimerPrescaleValue = Timer2Prescale_16;
    } else {
        TimerPrescaleBits = 0;                // Prescaler = 1
        TimerPrescaleValue = Timer2Prescale_1;
    }

    // Choose internal oscillator frequency based on FPWM resolution
    if (FPWM > _resolution)               { clockSelectBits = 7; FOSC = InternalOsc_8MHz; }
    else if (FPWM > (_resolution >>= 1))  { clockSelectBits = 6; FOSC = InternalOsc_4MHz; }
    else if (FPWM > (_resolution >>= 1))  { clockSelectBits = 5; FOSC = InternalOsc_2MHz; }
    else if (FPWM > (_resolution >>= 1))  { clockSelectBits = 4; FOSC = InternalOsc_1MHz; }
    else if (FPWM > (_resolution >>= 1))  { clockSelectBits = 3; FOSC = InternalOsc_500KHz; }
    else if (FPWM > (_resolution >>= 1))  { clockSelectBits = 2; FOSC = InternalOsc_250KHz; }
    else if (FPWM > (_resolution >>= 1))  { clockSelectBits = 1; FOSC = InternalOsc_125KHz; }
    else                                  { clockSelectBits = 0; FOSC = InternalOsc_31KHz; }

    // Calculate PR2 using formula: PR2 = (Fosc / (4 * Prescaler * FPWM)) - 1
    period = ((float)FOSC / (4.0 * (float)TimerPrescaleValue * (float)FPWM)) - 1.0;
    period = round(period);               // Round to nearest whole number

    // Set internal oscillator frequency using OSCCON (if using internal clock)
    OSCCON = (unsigned char)(((clockSelectBits & 0x07) << 4) | 0x02);

    PR2 = (unsigned char)period;                    // Set calculated PR2 value
    T2CON =(uint8_t) TimerPrescaleBits;           // Set prescaler
    TMR2 = 0;                             // Clear Timer2 register
    T2CONbits.TMR2ON = 1;                // Turn on Timer2

    return (int)period;                  // Return the computed period value
}

// Sets PWM duty cycle (10-bit resolution) based on % value
void SetDutyCycleTo(float Duty_cycle, int Period)
{
    uint16_t PWM10BitValue;

    // Calculate 10-bit PWM value: DutyCycle = 4 * (PR2 + 1) * (Duty% / 100)
    PWM10BitValue = (uint16_t)(4.0 * ((float)Period + 1.0) * (Duty_cycle / 100.0));

    CCPR1L = (uint8_t)(PWM10BitValue >> 2);                     // Store upper 8 bits
    CCP1CON = (uint8_t)(((PWM10BitValue & 0x03) << 4) | 0x0C);    // Lower 2 bits in CCP1CON<5:4>, keep PWM mode
}
