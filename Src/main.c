#include"FreeRTOS_demo.h"

Motor_t Motor;


int main(void)
{
	
	Motor_Init(&Motor);
	Serial_Init();
	OLED_Init();
	Limit_Init();
  RS485_Init();
	OLED_ShowString(2,1,"DIST:");
	OLED_ShowString(3,1,"TEMP:");
	Motor_Start(&Motor);
	
  Task_Start();

}
