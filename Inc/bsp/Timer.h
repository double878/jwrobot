#ifndef _TIMER_H
#define _TIMER_H
#include "stm32f10x.h"                  // Device header
#include"Motor.h"

#define TIM_PRESCALER             9
#define TIM_AFTER_PRESCALER_FRENQ 7200000
#define TIM5_ARR    (TIM_AFTER_PRESCALER_FRENQ/1000) - 1
#define TIM5_PSC     TIM_PRESCALER




void Motor_Timer_Init(uint16_t psc,uint16_t arr);




#endif
