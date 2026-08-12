#include"speed.h"
extern Motor_t Motor;
uint16_t AccStep[ACC_STEP_NUM];
/*     S曲线原型根据S曲线生成一系列ARR的值    */
void Curive_Init(uint16_t *pbuff,uint32_t fre_max,uint32_t fre_min,int16_t len)
{
	int16_t i;
	uint16_t flexible=4;
	float deno=fre_max-fre_min;
	float delt;
	float melo;
	float fre;
	for(i=0;i<len;i++)
	{
		melo=flexible*(i-len/2)/(len/2);
		delt=1/(1+expf(-melo));
		fre=deno*delt;
		pbuff[i]=(uint16_t)(TIM_AFTER_PRESCALER_FRENQ/fre-1);
	}
}


/*        速度调节的状态机    */
void Speed_Adjust(void)
{
	switch(Motor.Status)
	{
		case SPEED_ACC:
		{
			if(Motor.ACC_Count<ACC_STEP_NUM)
			{
				TIM5->ARR=AccStep[Motor.ACC_Count];
				TIM5->CCR1=AccStep[Motor.ACC_Count]/2;
				Motor.ACC_Count++;
			}
			else
			{
				Motor.Status=SPEED_STABLE;
				Motor.ACC_Count--;
			}
			break;
		}
		
		
		case SPEED_STABLE:
		{
			TIM5->ARR=AccStep[ACC_STEP_NUM-1];
			TIM5->CCR1=AccStep[ACC_STEP_NUM-1]/2;
			break;
		}
		
		case SPEED_DIS:
		{
			if(Motor.ACC_Count>=0)
			{
				TIM5->ARR=AccStep[Motor.ACC_Count];
				TIM5->CCR1=AccStep[Motor.ACC_Count]/2;
				Motor.ACC_Count--;
			}
			else
			{
				Motor.ACC_Count++;
				TIM5->ARR=AccStep[0];
				TIM5->CCR1=AccStep[0]/2;
			}
			
			break;
		}
		default:
			break;
		
	}
}