/* 
 * File:   IR_Sensor.h
 * Author: Punith B
 *
 * Created on 14 May, 2025, 11:30 AM
 */

#include "config.h"

#define IR_INPUT   PORTAbits.RA1     // IR sensor connected to RA1
#define IR_DIR     TRISAbits.TRISA1  // Set direction of RA1

#define LED_PIN_DIR TRISBbits.TRISB1

#define LED_PIN1 LATBbits.LATB1

#define LED_OFF 0x00
#define LED_ON 0x01

#define ADCON1_CONFIG1  0x0F         //Set all pins as Digital

#define IN 0x01
#define OUT 0x00

void IR_Sensor_Init();