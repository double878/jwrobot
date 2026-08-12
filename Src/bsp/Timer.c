#include"Timer.h"
extern Motor_t Motor;

void Motor_Timer_Init(u16 arr,u16 psc)
{  
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5,ENABLE);
	
	GPIO_InitTypeDef GPIO_Initstruct;
	GPIO_Initstruct.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_Initstruct.GPIO_Pin=GPIO_Pin_0;
	GPIO_Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Initstruct);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitstruct;
	TIM_TimeBaseStructInit(&TIM_TimeBaseInitstruct);
	TIM_TimeBaseInitstruct.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeBaseInitstruct.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitstruct.TIM_Period=arr;
	TIM_TimeBaseInitstruct.TIM_Prescaler=psc;
	TIM_TimeBaseInitstruct.TIM_RepetitionCounter=0xFF;
	TIM_TimeBaseInit(TIM5,&TIM_TimeBaseInitstruct);
	
	TIM_ITConfig(TIM5,TIM_IT_Update,ENABLE );  
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM5_IRQn;   //TIM2中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;  //先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;  //从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器
	
	TIM_OCInitTypeDef TIM_OCInitstruct;
	TIM_OCStructInit(&TIM_OCInitstruct);
	TIM_OCInitstruct.TIM_OCIdleState=TIM_OCIdleState_Reset;
	TIM_OCInitstruct.TIM_OCMode=TIM_OCMode_PWM1;
	TIM_OCInitstruct.TIM_OCPolarity=TIM_OCPolarity_High;
	TIM_OCInitstruct.TIM_OutputState=TIM_OutputState_Enable;
	TIM_OCInitstruct.TIM_Pulse=0;
	TIM_OC1Init(TIM5,&TIM_OCInitstruct);
	
	TIM_OC1PreloadConfig(TIM5,TIM_OCPreload_Enable);
	TIM_ARRPreloadConfig(TIM5,ENABLE);
	TIM_Cmd(TIM5,DISABLE);
}

void TIM5_IRQHandler(void)   //TIM5中断
{
		if (TIM_GetITStatus(TIM5, TIM_IT_Update) != RESET) {
			    Motor.Pulse_Count++;
			    if(Motor.Pulse_Count>=PULSE_NUM)
					{
					  Motor.Status=SPEED_DIS;
						Motor.Speed=TIM_AFTER_PRESCALER_FRENQ/(TIM5->ARR+1);
						Motor.Pulse_Count=0;
					}
					
			    Speed_Adjust();
					
      TIM_ClearITPendingBit(TIM5, TIM_IT_Update );  //清除TIMx更新中断标志 
   }
}

	

