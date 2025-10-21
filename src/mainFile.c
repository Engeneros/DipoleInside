#include <stm32f10x.h>   
#include <UART1.h>
#include <time.h>
#include <PrgDelay.h>
#include <GPIO.h>
#include <stdio.h>
#include <string.h>
#define _USE_MATH_DEFINES
#include <math.h>

//C:\Users\Olga\AppData\Local\Arm\Packs\Keil\STM32F1xx_DFP\2.4.0\Device\Include\stm32f10x.h

void SendResult (float val)
{
	char buff [16];
	sprintf(buff, "%f4.1", val);
	UART1_SendString(buff, strlen(buff));	
}

//copies the accepted string ending with a special character (';' or <ENTER>) to the buffer.
//return string len in bfr
int GetAnyStr(char* bfr)
{
	return 0;
}	

int Parser(char* buff, unsigned int len)
{
	int ret;	
}

int GetCmd()
{
	int ret;
	char buff[32];
	ret = GetAnyStr(*buff); 
	if( ret > 0)
	{
//	Command Parsing
		ret = Parser(buff, ret);
	}
	return ret;
		
}





int main (void)
{

	// period of timer 2 is measured by using timer 4	
	double MyM_PI  = 3.14;//4*atan(1);
	
	RCC->APB2ENR |= 0x1D;// GPIO A & B & C  & AFIO  clock enable
	RCC->APB2ENR |= 1 << 14; //UART1 clock enable
	RCC->APB2ENR |= 1 << 11; //TIM1 clock enable
	RCC->APB1ENR |= 1 | 4; //TIM2 & TIM4  clock enable
//	UART1_ini();
	Timer2ini();
	Timer1ini();
//	Timer4ini();
	//Отключаем JTAG, SWD подключён 
	AFIO->MAPR &= (unsigned int) ~(0x00000007 << 24);//
	AFIO->MAPR |= (unsigned int) (0x00000002 << 24);
	
		
	SetPortToInput(GPIOB, 7); // 7 is compared with timer 4 channel 2
	SetPortToOutput(GPIOA, 6);
	SetPortToOutput(GPIOC, 13);
	
	
	
	// pb01 pb03 
	
	//NVIC_EnableIRQ (TIM2_IRQn);
//	NVIC_EnableIRQ (TIM4_IRQn);
//	NVIC_EnableIRQ(USART1_IRQn);

	//NVIC_SetPriority (TIM2_IRQn, 4);
//	NVIC_SetPriority (TIM4_IRQn, 3);
	
	
	//EXTI->IMR |= 2;
//	EXTI->IMR |= 8; // is not masked
//	__enable_irq ();

	
//D:\D\Proj\Tuto\DT\PWM delta time9\RTE\Device\STM32F103C8\startup_stm32f10x_md.s	
//C:\Users\chernovskiy\AppData\Local\Arm\Packs\Keil\STM32F1xx_DFP\2.4.0\Device\Include\system_stm32f10x.h
//C:\Users\chernovskiy\AppData\Local\Arm\Packs\Keil\STM32F1xx_DFP\2.4.0\Device\Include\stm32f10x.h
//D:\D\Proj\Tuto\DT\PWM delta time9\RTE\Device\STM32F103C8\system_stm32f10x.c
	char buff[32];
//	DMAini();
// ADCs Ini	
	while(1)
	{
		//GPIOA->ODR ^= 1;
//Get command 
		while(GetCmd() == 0)
			
//Execute command
//		Temperature Measurement	
//      		

//      Current0 Measurement		
//		Current1 Measurment
// 		Current2 Measurment		
//Send  Measurment Result 

			
		
//Get Temperature Sensor Data		
		DelayMs(500);
		GPIOC->BSRR = 1<<13;
		DelayMs(500);
		GPIOC->BRR = 1 << 13;
	//	UART1_SendByte('x');
	}

}




