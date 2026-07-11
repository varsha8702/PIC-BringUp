/* 
 * File:   IR_Sensor.c
 * Author: Punith B
 *
 * Created on 14 May, 2025, 11:30 AM
 */

#include "config.h"
#include "IR_Sensor.h"
 
void IR_Sensor_Init(){
       ADCON1 = 0x0F;    // Make all analog pins digital I/O
       IR_DIR = IN;      // Set RA1 as input (IR sensor)
      LED_PIN_DIR = OUT;    // Set TRISD as output (LED on RD0)
      LED_PIN1 = OUT;     // Initialize PORTD to 0 (LED OFF)
}