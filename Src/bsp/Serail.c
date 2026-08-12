#include"Serial.h"
uint8_t Receive_Buf[Receive_len];
uint8_t USART_RXCount=0;
uint8_t USART_RXFinished=0;
void Serial_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
	
	GPIO_PinRemapConfig(GPIO_PartialRemap_USART3,ENABLE);
	
	/*   ÅäÖÃTXÒý½Å   */
	GPIO_InitTypeDef GPIO_Initstruct;
	GPIO_Initstruct.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_Initstruct.GPIO_Pin=GPIO_Pin_10;
	GPIO_Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOC,&GPIO_Initstruct);
	
	/*   ÅäÖÃRXÒý½Å   */
	GPIO_Initstruct.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_Initstruct.GPIO_Pin=GPIO_Pin_11;
	GPIO_Initstruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOC,&GPIO_Initstruct);
	
	/*    ÅäÖÃ´®¿Ú    */
	USART_InitTypeDef USART_Initstruct;
	USART_Initstruct.USART_BaudRate=115200;
	USART_Initstruct.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	USART_Initstruct.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;
	USART_Initstruct.USART_Parity=USART_Parity_No;
	USART_Initstruct.USART_StopBits=USART_StopBits_1;
	USART_Initstruct.USART_WordLength=USART_WordLength_8b;
	USART_Init(USART3,&USART_Initstruct);
	
	USART_ITConfig(USART3,USART_IT_IDLE,ENABLE);
	NVIC_InitTypeDef NVIC_Initstruct;
	NVIC_Initstruct.NVIC_IRQChannel=USART3_IRQn;
	NVIC_Initstruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Initstruct.NVIC_IRQChannelPreemptionPriority=3;
	NVIC_Initstruct.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&NVIC_Initstruct);
	
	USART_DMACmd(USART3,USART_DMAReq_Rx,ENABLE);
	DMA_InitTypeDef DMA_Initstruct;
	DMA_Initstruct.DMA_BufferSize=Receive_len;
	DMA_Initstruct.DMA_DIR=DMA_DIR_PeripheralSRC;
	DMA_Initstruct.DMA_M2M=DMA_M2M_Disable;
	DMA_Initstruct.DMA_MemoryBaseAddr=(uint32_t)Receive_Buf;
	DMA_Initstruct.DMA_MemoryDataSize=DMA_MemoryDataSize_Byte;
	DMA_Initstruct.DMA_MemoryInc=DMA_MemoryInc_Enable;
	DMA_Initstruct.DMA_Mode=DMA_Mode_Normal;
	DMA_Initstruct.DMA_PeripheralBaseAddr=(uint32_t)&(USART3->DR);
	DMA_Initstruct.DMA_PeripheralDataSize=DMA_PeripheralDataSize_Byte;
	DMA_Initstruct.DMA_PeripheralInc=DMA_PeripheralInc_Disable;
	DMA_Initstruct.DMA_Priority=DMA_Priority_Medium;
	DMA_Init(DMA1_Channel3,&DMA_Initstruct);
	DMA_Cmd(DMA1_Channel3,ENABLE);
	
	USART_Cmd(USART3,ENABLE);
	
}

int fputc(int ch,FILE *f)
{
	USART_SendData(USART3,(uint8_t)ch);
	while(USART_GetFlagStatus(USART3,USART_FLAG_TC)==RESET);
	return ch;
}









