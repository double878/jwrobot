#ifndef _MOTOR_H
#define _MOTOR_H
#include "stm32f10x.h"                  // Device header
#include"Timer.h"
#include"Delay.h"
#include"Limit.h"
#include"speed.h"

#define MAX_SPEED	  4000	      
#define MIN_SPEED   1000		    
#define ACC_STEP_NUM 1000

#define FSPR   			200         
#define MICRO_STEP  16		       
#define SPR  (FSPR*MICRO_STEP)  
#define PULSE_NUM 4600      


typedef enum
{
  SPEED_ACC=0,
  SPEED_STABLE,
  SPEED_DIS,
  SPEED_STOP	
	
}Motor_run_state;

typedef enum
{
    FORWARD = 0,  
    BACKWARD      
}Motor_Dir_e;

typedef enum
{
    ENA = 0,     
    DIS          
}Motor_En_e;



typedef struct{
  Motor_Dir_e    Motor_Dir;     
	Motor_En_e     Motor_En;      
  uint16_t       Speed;  
  int16_t       ACC_Count;
	uint16_t       ACC_MAX;
	uint16_t       Pulse_Count;
  Motor_run_state   Status;
}Motor_t;


void Motor_DIR(Motor_Dir_e val);
void Motor_EN(Motor_En_e val);
void Motor_Speed(uint16_t speed);
void Motor_Init(Motor_t* Motor);
void Motor_Start(Motor_t* Motor);
void Motor_ChangeDir(Motor_t* Motor);
void Motor_Stop(Motor_t* Motor);
void Motor_Resume(Motor_t* Motor);
void Motor_Check(Motor_t* Motor);




#endif
