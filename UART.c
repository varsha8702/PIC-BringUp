/* 
 * File:   UART.c
 * Author: Punith B
 *
 * Created on 19 May, 2025, 11:30 AM
 */

#include "config.h"
#include "UART.h"

void Initialize_UART(void)
{
    LED_PIN_DIR = OUT;  // Set LED pin as output
    LED_PIN = LED_OFF;  // Turn off LED initially

    UART_TX_TRIS = OUT; // TX pin as output
    UART_RX_TRIS = IN; // RX pin as input

    SPBRG = ((_XTAL_FREQ / 16) / Baud_rate) - 1; // Set baud rate
    BRGH = 1;  // High speed

    SYNC = 0;  // Set to asynchronous mode
    SPEN = 1;   // Enable serial port (enables TX and RX pins)

    TXEN = 1;  // Enable transmission
    CREN = 1;  // Enable reception

    TX9 = 0;     // Set transmission to 8-bit
    RX9 = 0;     // Set reception to 8-bit
}

void UART_send_char(char bt)
{
    while (!TXIF);   // Wait until TXIF (transmit buffer) is empty
    TXREG = bt;      // Load the character into TXREG to send
}

char UART_get_char()
{
    if (OERR)  // Check if overrun error occurred
    {
        CREN = 0;    // Clear the overrun error by resetting CREN
        CREN = 1;    // Re-enable continuous reception
    }
    while (!RCIF);  // Wait for receive buffer
    return RCREG;
}

void UART_send_string(char* st_pt)
{
    while (*st_pt)
        UART_send_char(*st_pt++);
}

void UART_process_command(char command)
{
    if (command == '1')
    {
        LED_PIN = LED_ON;
        UART_send_string("RED LED -> ON");
        UART_send_char(10);  // New line
    }
    else if (command == '0')
    {
       LED_PIN = LED_OFF;
        UART_send_string("RED -> OFF");
        UART_send_char(10);  // New line
    }
}