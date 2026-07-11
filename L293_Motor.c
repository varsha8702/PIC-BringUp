/* 
 * File:   L293_Motor.c
 * Author: Punith B
 *
 * Created on 05 May, 2025, 11:30 AM
 */

#include "config.h"
#include "L293_Motor.h"

void MOTOR_Init(void)
{
    MOTORA_IN1_DIR = OUT;  
    MOTORA_IN2_DIR = OUT; 
    MOTORB_IN3_DIR = OUT; 
    MOTORB_IN4_DIR = OUT; 
    
    MOTOR_CLEAR = OUT;   //Clear LATDENA_DIR = OUT;
    ENB_DIR = OUT;
    
    ENA_DIR =OUT;

    ENA = IN;
    ENB = IN;
    

}
// Motor A Functions
void MotorA_Forward() {
    MOTORA_IN1 = IN;
    MOTORA_IN2 = OUT;
}
 
void MotorA_Backward() {
    MOTORA_IN1 = OUT;
    MOTORA_IN2 = IN;
}
 
void MotorA_Stop() {
    MOTORA_IN1 = OUT;
    MOTORA_IN2 = OUT;
}
 
// Motor B Functions
void MotorB_Forward() {
    MOTORB_IN3 = IN;
    MOTORB_IN4 = OUT;
}
 
void MotorB_Backward() {
    MOTORB_IN3 = OUT;
    MOTORB_IN4 = IN;
}
 
void MotorB_Stop() {
    MOTORB_IN3 = OUT;
    MOTORB_IN4 = OUT;
}
 