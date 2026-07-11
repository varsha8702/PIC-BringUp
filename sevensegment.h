/* 
 * File:   sevensehment.h
 * Author: Punith B
 *
 * Created on 07 May, 2025, 11:30 AM
 */

#include "config.h"

#define DISP_DIR  TRISD 
#define DISP_DIGIT  TRISE

#define PORT_E_CONFIG ADCON1

#define DIS_ACT PORTE
#define DIS_OUT PORTD

#define IN 0x01
#define OUT 0x00

#define SEG1_ONES_ENABLE 0x01  //Enable first ditit 
#define SEG2_TENS_ENABLE 0x02  //Enable second digit 

#define CONFIG_DIO 0x0F /* PCFG bits of ADCON1 are set HIGH to make Digital I/O */

extern const unsigned char seg_code[10]; // Segment code array

// Function prototypes
void display_number(unsigned char number);  // Function to display the number on the 7-segment display

void SEG_Init(void);

void SEG_DisplayNumber(unsigned char number) ;