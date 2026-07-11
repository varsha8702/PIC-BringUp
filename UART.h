/* 
 * File:   UART.h
 * Author: Punith B
 *
 * Created on 19 May, 2025, 11:30 AM
 */

#include "config.h"

#define Baud_rate 9600

#define LED_PIN_DIR TRISBbits.TRISB3
#define LED_PIN LATBbits.LATB3

#define UART_TX_TRIS TRISCbits.TRISC6   // TX pin direction
#define UART_RX_TRIS  TRISCbits.TRISC7   // RX pin direction   

#define IN 0x01
#define OUT 0x00

#define LED_ON 0x01
#define LED_OFF 0x00

void Initialize_UART(void);
void UART_send_char(char bt);
char UART_get_char(void);
void UART_send_string(char* st_pt);
void UART_process_command(char command);