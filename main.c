/*
 * File:   LedBlink_main.c
 * Author: Punith B
 *
 * Created on 15 January, 2025, 7:47 PM
 */
#include<stdio.h>
#include "config.h"
#include "LCD_16x2.h"
#include "Key_Press.h"
#include "interfaceSelector.h"
#include "keypad.h"
#include "sevensegment.h"
#include "L293_Motor.h"
#include "LM35_Sensor.h"
#include "IR_Sensor.h"
#include "UART.h"
#include "HCSR04_Ultrasonic_Sensor.h"
#include "spi.h"
#include "EEPROM.h"
#include "servo.h"
#include "74HC595ShiftReg.h"

void main(void) {


#if(BLINK_LED_INTERFACE_ENABLE == STD_ON)

    TRISDbits.RD0 = 0x00; /* Set PORTD Pin 0 as output for LED */

    while (TRUE) /* Run Continuously */ {
        LATDbits.LATD0 = HEX_ON; /* Turn ON the LED    */
        __delay_ms(5000); /* Delay by 1 sec     */
        LATDbits.LATD0 = HEX_OFF; /* Turn OFF the LED   */
        __delay_ms(1000); /* Delay by 1 sec     */
    }

#endif
    
#if(KEYPRESS_LED_INTERFACE_ENABLE == STD_ON)

    /* Set the Pin Directions*/
    KEYPRESS_LED_DIR = OUTPUT; /* Set PORTD Pin 0 as output for LED */
    KEYPRESS_KEY_DIR = INPUT; /* Set PORTB Pin 0 as input for KEYPress */
    
    KEYPRESS_LED = STD_OFF; /* Initialize the output/LED */

    while (TRUE) /* Run Continuously */ {
        
        if(STD_ON == KEYPRESS_KEY)
        {
            KEYPRESS_LED = STD_ON;
        }
        else
        {
            KEYPRESS_LED = STD_OFF;
        }
          
    }

#endif
    
#if(LED_TOGGLE_KEYPRESS_DEBOUNCE_ENABLE == STD_ON)

    /* Set the Pin Directions*/
    KEYPRESS_LED_DIR = OUTPUT; /* Set PORTD Pin 0 as output for LED */
    KEYPRESS_KEY_DIR = INPUT; /* Set PORTB Pin 0 as input for KEYPress */
    
    KEYPRESS_LED = STD_OFF; /* Initialize the output/LED */
    
    boolean keypressState = FALSE;

    while (TRUE) /* Run Continuously */ {
        
        /* Check for Key Press*/
        if(STD_ON == KEYPRESS_KEY && FALSE == keypressState)
        {
            __delay_ms(20); /*De-bounce delay to ensure the key-press*/
            
            if(STD_ON == KEYPRESS_KEY)
            {
                keypressState = TRUE;         /* Remember the State*/
                
                KEYPRESS_LED = !KEYPRESS_LED; /* Valid Key-press */
            }
                            
        }
        
        /* Check for Key Release*/
        if(STD_OFF == KEYPRESS_KEY && TRUE == keypressState)
        {
            __delay_ms(20);  /*De-bounce delay to ensure the key-press*/
            
            if(STD_OFF == KEYPRESS_KEY)
            {
                keypressState = FALSE;         /* Ready to detect next press */              
            }
            
        }
        
    }
    #endif

 #if(LCD_16x2_LCD_INTERFACE_ENABLE == STD_ON)

    LCD_Init(); 
    LCD_SetCursor(1, 3);
    LCD_WriteText("Hello Embtron:");

#endif   
    
#if(KEYPAD_INTERFACE_ENABLE == STD_ON)
    u8_t key;

    // Initialize the LCD
    LCD_Init(); // Initialize LCD
    LCD_SetCursor(1, 3); // Set cursor to the first row, third column
    LCD_WriteText("Press Key:");

    // Initialize the Keypad
    Initialize_Keypad();

    while (1) {
        // Get the pressed key from the keypad
        key = getKey();

        if (key != NO_KEY) { // If a valid key is pressed
            LCD_Clear(); // Clear the LCD screen
            LCD_SetCursor(1, 1); // Set cursor to the first row, first column
            LCD_WriteText("Key Pressed:"); // Display message
            LCD_SetCursor(2, 1); // Set cursor to the second row
            LCD_WriteChar(key); // Display the pressed key on the LCD
        }
    }


#endif
#if(SEVEN_SEGMENT_INTERFACE_ENABLE == STD_ON)


    unsigned char i;
    SEG_Init(); // Function to initialize 7-segment
    for (i = 60; i >= 0; i--) {
        SEG_DisplayNumber(i); // Display the number on the 7-segment display
        __delay_ms(500); // Wait for 500ms
    }
    while (1) {
        // Infinite loop 

    }
#endif




#if(L293_MOTOR_INTERFACE_ENABLE == STD_ON)
    MOTOR_Init();

    while (1) {

        // Both motors forward
        MotorA_Forward();
        MotorB_Forward();
        __delay_ms(2000);

        // Stop both motors
        MotorA_Stop();
        MotorB_Stop();
        __delay_ms(1000);

        // Both motors backward
        MotorA_Backward();
        MotorB_Backward();
        __delay_ms(2000);

        // Stop both motors
        MotorA_Stop();
        MotorB_Stop();
        __delay_ms(1000);

    }
#endif

#if(LM35_SENSOR_INTERFACE_ENABLE == STD_ON && LCD_16x2_LCD_INTERFACE_ENABLE == STD_ON )

    char string[16];
    ADC_Init();
    LCD_Init();

    while (1) {
                
      float  tempC =  ADC_GetTemperature();          
        sprintf(string, "Temp: %.2f C", tempC);     // Format string

        LCD_SetCursor(1, 1);
        LCD_WriteText(string);

        __delay_ms(1000);
    }

#endif
#if(IR_SENSOR_INTERFACE_ENABLE == STD_ON)
    IR_Sensor_Init();

    while (1) {
        if (IR_INPUT == 0) {
            LED_PIN1 = LED_OFF;  //Object detected ? turn ON
        } else {
           LED_PIN1 = LED_ON;  // No object ? turn OFF LED
        }
       
    }

#endif

#if(SERIAL_COM_UART_INTERFACE_ENABLE == STD_ON)
   int get_value;
 

    Initialize_UART();     // Initialize UART
    UART_send_string("UART Module Initialized and active");    // Send initialization message via UART

    while (1)
    {
        get_value = UART_get_char();          //read a character received via UART
        UART_process_command(get_value);      // Process the received character
    }  
#endif   

#if(HCSR04_ULTRASONIC_SENSOR_INTERFACE_ENABLE == STD_ON && LCD_16x2_LCD_INTERFACE_ENABLE == STD_ON)
  
    HCSR04_Init();   // Initialize HC-SR04 ultrasonic sensor 
    LCD_Init();      // Initialize 16x2 LCD display

    while(1)
    {
        unsigned int dist = HCSR04_Read();     // Read distance from ultrasonic sensor
        DisplayDistance(dist);                 // Display the measured distance on LCD
        __delay_ms(500);                        
    } 
    
#endif
    
#if(SERIAL_COM_SPI_INTERFACE_ENABLE == STD_OFF)
    SPI_LED_Init();                     // Init LED pins
    SPI_Init_Master(SPI_MODE_0, 16);    // SPI Mode 0, Fosc/16

    while (1) {
        SPI_Write(0x55);                // Write byte
        __delay_ms(1000);              // Delay 1s
        uint8_t data = SPI_Read();      // Read byte
        __delay_ms(1000);              // Delay 1s
    }
    
#endif

#if(EEPROM_RTC_INTERFACE_ENABLE == STD_ON && LCD_16x2_LCD_INTERFACE_ENABLE == STD_ON)
   uint8_t val;
    char buffer[16];

    I2C_Init();
    LCD_Init();

    EEPROM_Write(0x00, 0x55);
    val = EEPROM_Read(0x00);

    LCD_SetCursor(1, 1);
    LCD_WriteText("EEPROM Read:");

    LCD_SetCursor(2, 1);
    sprintf(buffer, "0x%02X", val);
    LCD_WriteText(buffer);

    while (1);
#endif

#if(SERVO_MOTOR_INTERFACE_ENABLE == STD_ON)
    int Period;

PWM_Init();                // Initialize CCP1 module and set RC2 as PWM output

Period = setPeriodTo(50);  // Configure Timer2 and PR2 for 50Hz PWM frequency
                           // The function also sets the appropriate internal oscillator frequency

while (1)                  // Infinite loop to vary duty cycle continuously
{
    SetDutyCycleTo(3.0, Period);   // Set PWM duty cycle to 3%
    __delay_ms(1000);              // Wait for 1 second

    SetDutyCycleTo(7.0, Period);   // Set PWM duty cycle to 7%
    __delay_ms(1000);              // Wait for 1 second

    SetDutyCycleTo(12.0, Period);  // Set PWM duty cycle to 12%
    __delay_ms(1000);              // Wait for 1 second
}    
#endif

#if ( SHIFT_REGISTER_74HC595  == STD_ON)
   system_init(); // Setup TRISB
    while (1) {
        data_submit(0x00);    // All OFF
        __delay_ms(100);

        for (int i = 7; i >= 0; i--) {
            data_submit((uint8_t)(1 << i)); // Shift single bit
            __delay_ms(1000);
        }

        data_submit(0xFF);    // All ON
        __delay_ms(100);
    }
    

#endif
}
