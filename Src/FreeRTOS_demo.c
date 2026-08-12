#include"FreeRTOS_demo.h"

extern Motor_t Motor;
extern uint8_t limit_scan;
extern uint8_t  Move_End;
extern uint8_t   Move_Stop;
extern uint8_t Receive_Buf[Receive_len];
extern uint16_t RS485_RXData;
extern RS485_Typedef xRS485;
extern uint8_t USART_RXCount;
int16_t speed=MIN_SPEED;
extern uint16_t DIST_Data;
extern uint16_t TEMP_Data;
extern uint16_t AccStep[ACC_STEP_NUM];

#define Motor_Move_Task_Stack 256
#define Motor_Move_Task_PRIO 4
TaskHandle_t Motor_Move_Handler;
void Motor_Move_Task(void);

#define Motor_Control_Task_Stack 256
#define Motor_Control_Task_PRIO 2
TaskHandle_t Motor_Control_Handler;
void Motor_Control_Task(void);


#define RS485_Task_Stack 256
#define RS485_Task_PRIO 3
TaskHandle_t RS485_Handler;
void RS485_Task(void);



#define Print_Task_Stack 256
#define Print_Task_PRIO 3
TaskHandle_t Print_Handler;
void Print_Task(void);

QueueHandle_t sem_control;
QueueHandle_t queue_dist;
QueueHandle_t queue_temp;



void Task_Start(void)
{
	sem_control=xSemaphoreCreateBinary();
	queue_dist=xQueueCreate(10,sizeof(uint16_t));
	queue_temp=xQueueCreate(10,sizeof(uint16_t));
	
	xTaskCreate((TaskFunction_t)Motor_Move_Task,"Motor_Move_Task",Motor_Move_Task_Stack,NULL,Motor_Move_Task_PRIO,&Motor_Move_Handler);
	xTaskCreate((TaskFunction_t)Motor_Control_Task,"Motor_Control_Task",Motor_Control_Task_Stack,NULL,Motor_Control_Task_PRIO,&Motor_Control_Handler);
	xTaskCreate((TaskFunction_t)RS485_Task,"RS485_Task",RS485_Task_Stack,NULL,RS485_Task_PRIO,&RS485_Handler);
	xTaskCreate((TaskFunction_t)Print_Task,"Print_Task",Print_Task_Stack,NULL,Print_Task_PRIO,&Print_Handler);
	vTaskStartScheduler();
}


void Motor_Move_Task(void)
{
	while(1)
	{
		if(limit_scan==1&&Move_End==0)
	  {
			vTaskDelay(20);
			if((GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_13)==0)||(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_14)==0))
			{
				Move_End=1;
				limit_scan=0;
			}
	  } 
		Motor_Check(&Motor);
		vTaskDelay(100);
	}
}

void Motor_Control_Task(void)
{
	while(1)
	{
		xSemaphoreTake(sem_control,portMAX_DELAY);
		
		
		if(strcmp((char*)Receive_Buf,"STOP")==0)
		{
			Motor_Stop(&Motor);
	  }
			 
	  else if(strcmp((char*)Receive_Buf,"RESUME")==0)
		{
			Motor_Resume(&Motor);
		}
			 
			 
		else if(strcmp((char*)Receive_Buf,"SPEED_UP")==0)
		{
		  if(Motor.Status==SPEED_STABLE)
			{
				speed+=100;
				Curive_Init(AccStep,speed,1,ACC_STEP_NUM);
				Motor_Speed(speed);
			}
				 
				 
		}
		else if(strcmp((char*)Receive_Buf,"SPEED_DOWN")==0)
		{
		  if(Motor.Status==SPEED_STABLE)
			{
				speed-=100;
				Curive_Init(AccStep,speed,1,ACC_STEP_NUM);
				Motor_Speed(speed);
			}
    }
    DMA_Cmd(DMA1_Channel3,DISABLE);
		DMA_SetCurrDataCounter(DMA1_Channel3,Receive_len);
		USART_RXCount=0;
		memset(Receive_Buf,0,Receive_len);
		DMA_Cmd(DMA1_Channel3,ENABLE);
		vTaskDelay(100);		
 }
}
	


void USART3_IRQHandler(void)
{
	if(USART_GetITStatus(USART3,USART_IT_IDLE)==SET)
	{
		uint8_t temp=USART3->SR;
		temp=USART3->DR;
		(void)temp;
		USART_RXCount=Receive_len-DMA_GetCurrDataCounter(DMA1_Channel3);
		Receive_Buf[USART_RXCount]='\0';
		
		BaseType_t pxHigherPriorityTaskWoken=pdFALSE;
		xSemaphoreGiveFromISR(sem_control,&pxHigherPriorityTaskWoken);
		portYIELD_FROM_ISR(pxHigherPriorityTaskWoken);
		 
	}
}



void RS485_Task(void)
{
	while(1)
	{
		Get_DISTdata();
		xQueueSend(queue_dist,&DIST_Data,portMAX_DELAY);
		Get_TEMPData();
		xQueueSend(queue_dist,&TEMP_Data,portMAX_DELAY);
		vTaskDelay(100);
	}	
	
}




void USART1_IRQHandler(void)
{
	if(USART_GetITStatus(USART1,USART_IT_RXNE)==SET)
	{
		USART_ClearITPendingBit(USART1,USART_IT_RXNE);
		xRS485.RS485ReceiveBuffer[xRS485.RS485_Count]=USART_ReceiveData(USART1);
		if(xRS485.RS485ReceiveBuffer[0]!=RADAR_ADDR)
		{
			xRS485.RS485_Count=0;
		}
		else
		{
			xRS485.RS485_Count++;
		}
		if(xRS485.RS485_Count>=RADAR_DATA_LEN)
		{
			xRS485.RS485_RX_FLAG=1;
		}
	}
	
}	





void Print_Task(void)
{
	uint16_t dist;
	uint16_t temp;
	while(1)
	{
		xQueueReceive(queue_dist,&dist,portMAX_DELAY);
		xQueueReceive(queue_dist,&temp,portMAX_DELAY);
		OLED_ShowNum(2,6,dist,3);
		OLED_ShowNum(3,6,temp,3);
		printf("DIST=%d\r\n",dist);
		printf("TEMP=%d\r\n",temp);
	  vTaskDelay(100);
	}
}







