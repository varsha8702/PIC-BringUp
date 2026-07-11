/* 
 * File:   HCSR04_Ultrasonic_Sensor.c
 * Author: Punith B
 *
 * Created on 21 January, 2025, 10:30 AM
 */

#include "config.h"
#include "HCSR04_Ultrasonic_Sensor.h"
#include "LCD_16x2.h"

void HCSR04_Init(void)
{
    ADCON1 = 0x0F;         // Configure all pins as digital I/O
    TRIGGER_OUT = OUT;     // Trigger as output
    ECHO_IN = IN;          // Echo as input
    TRIGGER = 0;           // Initialize trigger pin to LOW
}

unsigned int HCSR04_Read(void)
{
   unsigned int time = 0;

    TRIGGER = 1;            // Send a 10us HIGH pulse to trigger the sensor
    __delay_us(10);
    TRIGGER = 0;

    while (!ECHO);  // Wait for echo pin to go high

    while (ECHO)   // Measure how long echo stays high
    {
        __delay_us(1);
        time++;
    }

    return time / 58;  // Convert time to distance in cm
}

void DisplayDistance(unsigned int dist)
{
    LCD_Clear();
    LCD_WriteText("Distance:");
    
    // Display individual digits of the distance value
    if (dist >= 100)
        LCD_Write((u8_t)((dist / 100) + '0'));
    if (dist >= 10)
        LCD_Write(((dist / 10) % 10) + '0');
    LCD_Write((dist % 10) + '0');

    LCD_WriteText(" cm");
}