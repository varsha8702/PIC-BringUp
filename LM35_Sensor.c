/* 
 * File:   LM35_Sensor.c
 * Author: Punith B
 *
 * Created on 05 May, 2025, 11:30 AM
 */
#include "config.h"
#include "LM35_Sensor.h"

 static uint16_t adc_val;
void ADC_Init() {
    SENSOR_DIR = IN; // RA0 input
    ADCON0 = ADC_START_CONVERSION;     // ADC ON, select AN0
    ADCON1 = ADCON1_CONFIG;     // AN0 analog, others digital
    ADCON2 = ADCON2_CONFIG;      // Right justified, Fosc/8
    
}

unsigned int ADC_Read() {
    ADCON0bits.GO = 1;             // Start conversion
    while (ADCON0bits.GO){         //Wait
        
    }
    return (uint16_t)(((uint16_t)(ADRESH << 8) + ADRESL)); // Combine 10-bit
   
}
float ADC_GetTemperature(void) {
     adc_val = ADC_Read();         // Read the ADC value
    float voltage = (adc_val * 5) / 1023.0;    // Convert ADC value to voltage
    float tempC = voltage * 100;               // LM35: 10mV/°C
    return tempC;
}