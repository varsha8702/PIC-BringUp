/* 
 * File:   LM35_Sensor.h
 * Author: Punith B
 *
 * Created on 05 May, 2025, 11:30 AM
 */

#include "config.h"

#define  SENSOR_DIR TRISAbits.TRISA0   //RA0 is the analog input pin

#define ADC_START_CONVERSION 0x01    //Start ADC conversion
#define ADCON1_CONFIG 0x0E           //Configure ADC: VDD/VSS as reference, analog channel selected
#define ADCON2_CONFIG 0xA9           //Configure ADC: Clock Fosc/16, 8 T_osc acquisition time, right justified result

#define IN 0x01
#define OUT 0x00

unsigned int ADC_Read();             //Function to read the ADC value (10-bit result)// Function to read the ADC value (10-bit result)
void ADC_Init() ;                    // Function to read the ADC value (10-bit result)
float ADC_GetTemperature(void) ;     // Function to get the temperature value by converting ADC reading to Celsius

