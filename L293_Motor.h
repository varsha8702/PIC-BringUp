/* 
 * File:   L293_Motor.h
 * Author: Punith B
 *
 * Created on 05 May, 2025, 11:30 AM
 */



#include "config.h"

#define MOTORA_IN1_DIR TRISDbits.RD0
#define MOTORA_IN2_DIR TRISDbits.RD1
#define MOTORB_IN3_DIR TRISDbits.RD2
#define MOTORB_IN4_DIR TRISDbits.RD3

#define MOTOR_CLEAR LATD

#define MOTORA_IN1 LATDbits.LATD0   // Motor A Forward

#define MOTORA_IN2 LATDbits.LATD1   // Motor A Backward

#define MOTORB_IN3 LATDbits.LATD2   // Motor B Forward

#define MOTORB_IN4 LATDbits.LATD3   // Motor B Backward

#define ENA_DIR TRISDbits.RD4
#define ENA     LATDbits.LATD4

#define ENB_DIR TRISDbits.RD5
#define ENB     LATDbits.LATD5


#define IN 0x01

#define OUT 0x00

void MOTOR_Init(void);
void MotorA_Forward();
void MotorB_Forward(); 
void MotorA_Stop();
void MotorB_Stop();
void MotorA_Backward();
void MotorB_Backward();
