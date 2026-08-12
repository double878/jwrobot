#ifndef _RS485_H
#define _RS485_H
#include "stm32f10x.h"                  // Device header
#include"Delay.h"
#include"OLED.h"
#include<stdio.h>
#include"FreeRTOS.h"
#include"task.h"

#define RADAR_DATA_LEN 0x07//雷达接收数据长度
#define RADAR_ADDR 0x12 //超声波雷达地址

#define READ 0x03 //读指令
#define WRITE 0x06 //写指令

#define USART1_RS485_RX_EN GPIO_ResetBits(GPIOA,GPIO_Pin_12);
#define USART1_RS485_TX_EN GPIO_SetBits(GPIOA,GPIO_Pin_12);

typedef struct
{
	uint8_t RS485_RX_FLAG;//接收完了标志位
	uint8_t RS485_Count;//记录目前接收的长度
	uint8_t RS485_Busy;//等待忙标志位
	uint8_t RS485ReceiveBuffer[10];
}RS485_Typedef;

void RS485_Init(void);
void USART_Write(uint8_t* buf,uint8_t len);
void RS485_TX(uint8_t uAdd,uint8_t uCmd,uint16_t uReg,uint16_t uData);
void RS485_RX(void);
void Get_DISTdata(void);
void Get_TEMPData(void);
#endif
