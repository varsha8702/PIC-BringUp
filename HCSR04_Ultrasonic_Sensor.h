/* 
 * File:   HCSR04_Ultrasonic_Sensor.h
 * Author: Punith B
 *
 * Created on 21 January, 2025, 10:00 AM
 */

#include "config.h"

// HC-SR04 pins
#define TRIGGER LATAbits.LATA0   // Output pin to send trigger pulse to the sensor
#define ECHO    PORTAbits.RA1    // Input pin to receive echo pulse from the sensor

#define TRIGGER_OUT TRISAbits.TRISA0   // Set direction of TRIGGER
#define ECHO_IN TRISAbits.TRISA1       // Set direction of ECHO

#define OUT 0x00
#define IN 0x01

void HCSR04_Init(void);
unsigned int HCSR04_Read(void);
void DisplayDistance(unsigned int dist);