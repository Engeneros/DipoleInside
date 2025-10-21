#include <stm32f10x.h>   
#include <GPIO.h>
#include <stdio.h>
#include <UART1.h>
#include <string.h>
//C:\Users\Olga\AppData\Local\Arm\Packs\Keil\STM32F1xx_DFP\2.4.0\Device\Include\stm32f10x.h


const unsigned int COMP2_FLAG = 1 << 2;
const unsigned int COMP3_FLAG = 1 << 3;
const unsigned int CAPT2_FLAG = 1 << 2; 
const unsigned int OVF_FLAG = 1;
unsigned int period = 0, status, time_1 = 0, delta_time, previous_time, tc4;


void TIM2_IRQHandler (void) // interruption
{
		 
}

//void SendString() {
//	
//	char str[32];
//	sprintf(str, "delta time = %u\n", delta_time);
//	for (int i = 0; str[i] != 0; i++) {
//		UART1_SendByte(str[i]);
//	}
//	sprintf(str, " TCNT4 = %u\n", tc4);
//	for (int j = 0; str[j] != 0; j++) {
//		UART1_SendByte(str[j]);
//	}
//}



//void TIM4_IRQHandler (void)
//{	
//	char buff[32];
////	UART1_SendByte('1');
//	status = TIM4->SR;
//	sprintf(buff, "stat %x\n", status);
//	UART1_SendString(buff, strlen(buff));

//	if ((status & OVF_FLAG) != 0) {
//		period++;
//		UART1_SendByte('2');
//		sprintf(buff, "++stat %x\n", status);
//		UART1_SendString(buff, strlen(buff));
//	}
//	if ((status & CAPT2_FLAG) != 0) {
//			
//			previous_time = time_1;
//			time_1 = TIM4->CCR2;
//			tc4 = time_1;
//			delta_time = time_1 + period * ( (uint32_t) (TIM4->ARR + 1))  - previous_time;
//			//SendString();
//			UART1_SendByte('3');
//			period  = 0;
//	}
//	TIM4->SR &= 0;	
//}


const unsigned int CC2_INT_EN = 1 << 2;
const unsigned int CC3_INT_EN = 1 << 3;
const unsigned int UPGR_INT_EN = 1;


//void Timer4ini(void)
//{
//	TIM4->CR1 = 0;
//	TIM4->PSC = 999;
//	TIM4->ARR = 0x1000;	
//	TIM4->CCMR1 = 2 << 8; // CC2 channel is configured as input, IC2 is mapped on TI1 7B 
//	TIM4->CCER = 1 << 4; 
//	//TIM4->CCMR1 = 1 << 8;
//	TIM4->DIER = UPGR_INT_EN | CC2_INT_EN; // Update interrupt enable or Capture/Compare 1 interrupt enable
//	//TIM4->CCR3 = 320;
////	TIM4->CCMR2 = 1;
//	TIM4->CR1 |= 1;
//}

//void Timer4ini(void)
//{
////	SetPortToOutput(GPIOB, 9);
////	SetPortToOutput(GPIOB, 8);
////	SetPortToOutput(GPIOC, 13);
//	TIM4->CR1 = 0;
//	TIM4->PSC = 2499;
//	TIM4->ARR = 0xFFFF;	
//	TIM4->CCMR1 = 2 << 8; // CC2 channel is configured as input, IC2 is mapped on TI1 7B 
//	TIM4->CCER = 1 << 4; 
//	//TIM4->CCMR1 = 1 << 8;
//	TIM4->DIER = CC2_INT_EN | UPGR_INT_EN ; // Update interrupt enable or Capture/Compare 1 interrupt enable
//	//TIM4->CCR3 = 320;
////	TIM4->CCMR2 = 1;
//	TIM4->SR = 0;
//	TIM4->CR1 |= 1;
//}


void Timer1ini(void)
{
	SetPortToAlternateOut(GPIOA, 8);
	SetPortToAlternateOut(GPIOA, 9);
	SetPortToAlternateOut(GPIOA, 10);
	SetPortToAlternateOut(GPIOA, 11);
	TIM1->CR1 = 0;// center aligned up & down cc Disable TIM2
	TIM1->PSC = 1;
	TIM1->ARR = 15000;


	TIM1->CCER = (3 << 12) | (3 << 8) | (3 << 4) | 3; // OCnum enable shift == (OCnum - 1) * 4

	TIM1->CCMR2 = 0x60 | (0x60 << 8);//OC3 0..1: OC3 - output, 3: preload en, 4..5 : toggle output
	TIM1->CCMR1 = 0x60 | (0x60 << 8);
	TIM1->CCR4 = 12000;
	TIM1->CCR3 = 10000;
	TIM1->CCR2 = 5000;
	TIM1->CCR1 = 2000;
//	TIM1->RCR = 255;
	TIM1->BDTR = 0xc000;
	TIM1->CR1 |= 1; //Enable TIM1	
}

void Timer2ini(void)
{
	SetPortToAlternateOut(GPIOA, 2);
	TIM2->CR1 = 0;// center aligned up & down cc Disable TIM2
	TIM2->PSC = 2;
	TIM2->ARR = 15000;


	TIM2->CCER = 3 << 8;// | (3 << 4); // OCnum enable shift == (OCnum - 1) * 4

	TIM2->CCMR2 = 0x60;//OC3 0..1: OC3 - output, 3: preload en, 4..5 : toggle output

	TIM2->CCR3 = 10000;

	TIM2->CR1 |= 1; //Enable TIM2	
}

void Tim2SetDuty3(uint16_t duty)
{
	TIM2->CCR3 = duty;
}