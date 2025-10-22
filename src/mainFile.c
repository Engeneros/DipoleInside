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

int HWBufDump(char* buf)
{
	int ret;
	return ret;
}

char* NextSymb(char* ptr, char* bg, char* fin)
{
	return (ptr < fin)? ++ptr : bg;
}


//Copiees all new symbols from hw buffer to accumulator
//copies the one oldest  accepted piece ending with a special character (';' or <ENTER>) to the bfr.
//return piece len 
#define ACCUMULATOR_LEN 128
int GetAnyStr(char* bfr)
{
	char fromHWBuff[64];
	char* tmp;
    char* hwPtr = fromHWBuff;
	char symb;
	int cnt = 0,  hwBufLen = HWBufDump(fromHWBuff);
	static char accumulator[ACCUMULATOR_LEN] = {0};
	char* accBorder = accumulator + ACCUMULATOR_LEN;
	static char* nextPiece; //pointer to first symb regular piece 
	static char* theEnd; //pointer to the last writed symbol in accumulator

	static int pieceCnt = 0; ////the number of pieces in the buffer separated from each other by special characters	  
	
	if(hwBufLen > 0)
		do
		{
			tmp = *NextSymb(theEnd, accumulator, accBorder);
			if(tmp != nextPiece)
			{
				theEnd =  tmp;
				*theEnd = *hwPtr++;
				if ((*theEnd == ';') || (*theEnd == 10))
					++pieceCnt;
			}
			else
				break;
		}
		while(--hwBufLen > 0);
	
//if there are already finished mowers in the accumulator, give the oldest one	
	if (pieceCnt > 0)
	{		
		do
		{ 	
			*bfr++ = *nextPiece;
			NextSymb(nextPiece, accumulator, accBorder);
			++cnt;
		}
		while ((symb != ';' ) && (symb != 10) );
		--pieceCnt;
	}	
	return cnt;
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




