#include"Motor.h"
#include"Limit.h"     
uint8_t        Move_End=0;     
uint8_t  Motor_GPIO_Flag=0;
extern uint8_t limit_scan;
extern uint16_t AccStep[ACC_STEP_NUM];

/*    电机方向控制     */
void Motor_DIR(Motor_Dir_e val)
{
	if(Motor_GPIO_Flag==0)
	{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE,ENABLE);
		GPIO_InitTypeDef GPIO_Initstruct;
		GPIO_Initstruct.GPIO_Mode=GPIO_Mode_Out_PP;
		GPIO_Initstruct.GPIO_Pin=GPIO_Pin_12;
		GPIO_Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
		GPIO_Init(GPIOE,&GPIO_Initstruct);
	}
	GPIO_WriteBit(GPIOE,GPIO_Pin_12,(BitAction)val);
}

/*     电机使能控制   */
void Motor_EN(Motor_En_e val)
{
	if(Motor_GPIO_Flag==0)
	{
	  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
		GPIO_InitTypeDef GPIO_Initstruct;
		GPIO_Initstruct.GPIO_Mode=GPIO_Mode_Out_PP;
		GPIO_Initstruct.GPIO_Pin=GPIO_Pin_11;
		GPIO_Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
		GPIO_Init(GPIOB,&GPIO_Initstruct);
		Motor_GPIO_Flag=1;
	}
	
	GPIO_WriteBit(GPIOB,GPIO_Pin_11,(BitAction)val);
}

/*   设置电机速度   */
void Motor_Speed(uint16_t speed)
{
	if(speed>MAX_SPEED)
	{
		speed=MAX_SPEED;
	}
	else if(speed<MIN_SPEED)
	{
		speed=MIN_SPEED;
	}
	
	TIM_SetAutoreload(TIM5,TIM_AFTER_PRESCALER_FRENQ/speed-1);
	TIM_SetCompare1(TIM5,(TIM_AFTER_PRESCALER_FRENQ>>1)/speed);
}


/*    初始化电机    */
void Motor_Init(Motor_t* Motor)
{
	Motor->Motor_Dir=FORWARD;
	Motor->Speed=MIN_SPEED;
	Motor->Motor_En=ENA;
	Motor->ACC_Count=0;
	Motor->ACC_MAX=ACC_STEP_NUM;
	Motor->Status=SPEED_ACC;
	Curive_Init(AccStep,MIN_SPEED,1,ACC_STEP_NUM);
	Motor_Timer_Init(TIM5_ARR,TIM5_PSC);
}

/*    启动电机    */
void Motor_Start(Motor_t* Motor)
{
	Motor_DIR(Motor->Motor_Dir);
	Motor_EN(Motor->Motor_En);
	TIM5->ARR = AccStep[0];
	TIM5->CCR1 = AccStep[0]/2;
	TIM_Cmd(TIM5,ENABLE);
}




/*    停止电机   */
void Motor_Stop(Motor_t* Motor)
{
	TIM_Cmd(TIM5,DISABLE);
}


/*    恢复电机   */
void Motor_Resume(Motor_t* Motor)
{
	TIM_Cmd(TIM5,ENABLE);
}

/*   切换电机方向   */
void Motor_ChangeDir(Motor_t* Motor)
{
	Motor_Stop(Motor);
	if(Motor->Motor_Dir==FORWARD)
	{
		Motor->Motor_Dir=BACKWARD;
	}
	else
	{
		Motor->Motor_Dir=FORWARD;
	}
	
	Motor_DIR(Motor->Motor_Dir);
	Motor_Resume(Motor);
}


/*   碰到限位后切换电机方向  */
void Motor_Check(Motor_t* Motor)
{
	if(Move_End==1)
	{
		Move_End=0;
		Motor_ChangeDir(Motor);
		Motor->Status=SPEED_ACC;
		Motor->Pulse_Count=0;
		Curive_Init(AccStep,Motor->Speed,1,ACC_STEP_NUM);
	}
}



