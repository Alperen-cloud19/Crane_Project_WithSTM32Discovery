#include "stm32f407xx.h"
#include <stdint.h>

__IO uint32_t pclk1 = 0;
__IO uint32_t pclk2 = 0;

TIM_HandleTypeDef_t TIM_Handle = { 0 };

static void GPIO_LedConfig();
static void TIM_TestConfig();
static void delay(int ms);

int main(void)
{
	RCC_GPIOA_CLOCK_ENABLE();
	RCC_GPIOD_CLOCK_ENABLE();
	RCC_TIM3_CLOCK_ENABLE();
	RCC_TIM6_CLOCK_ENABLE();
	RCC_ADC1_CLOCK_ENABLE();

	pclk1 = RCC_GetPClock2();
	pclk2 = RCC_GetPClock2();
    /* Loop forever */
	//for(;;);
	GPIO_LedConfig();
	TIM_TestConfig();
	while(1)
	{
		GPIO_TogglePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);
		delay(100);
		for(int i = 700; i < 2400; i++)
		{
			TIM_SetCompare(TIM3, TIM_CHANNEL_1, i);
			delay(1);
			TIM_SetCompare(TIM3, TIM_CHANNEL_2, i);
			delay(1);
		}
	}
}

static void GPIO_LedConfig()
{
	GPIO_InitTypeDef_t GPIO_InitStruct = { 0 };
	GPIO_InitStruct.pinNumber = (GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);
	GPIO_InitStruct.Mode = GPIO_OUTPUT_MODE;
	GPIO_InitStruct.OType = GPIO_OTYPE_PP;
	GPIO_InitStruct.PuPd = GPIO_PUPDR_NOPULL;
	GPIO_InitStruct.Speed = GPIO_OSPEED_LOW;

	GPIO_Init(GPIOD, &GPIO_InitStruct);
}

static void TIM_TestConfig()
{
	GPIO_InitTypeDef_t GPIO_TIM_InitStruct = { 0 };
	GPIO_TIM_InitStruct.pinNumber = (GPIO_PIN_6 | GPIO_PIN_7);
	GPIO_TIM_InitStruct.Mode = GPIO_AF_MODE;
	GPIO_TIM_InitStruct.OType = GPIO_OTYPE_PP;
	GPIO_TIM_InitStruct.PuPd = GPIO_PUPDR_NOPULL;
	GPIO_TIM_InitStruct.Speed = GPIO_OSPEED_HIGH;
	GPIO_TIM_InitStruct.Alternate = GPIO_AF2;

	GPIO_Init(GPIOA, &GPIO_TIM_InitStruct);

	TIM_Handle.Instance = TIM3;
	TIM_Handle.Init.Prescaler = 15;
	TIM_Handle.Init.Period = 19999;
	TIM_Handle.Init.AutoReloadPreload = TIM_ARPE_ENABLE;

	TIM_BaseInit(&TIM_Handle);

	TIM_PWM_ChannelConfig(TIM3, TIM_CHANNEL_1);
	TIM_PWM_ChannelConfig(TIM3, TIM_CHANNEL_2);

	TIM_SetCompare(TIM3, TIM_CHANNEL_1, 1500);
	TIM_SetCompare(TIM3, TIM_CHANNEL_2, 1000);

	TIM_PeriphCmd(TIM3, ENABLE);
}

static void delay(int ms)
{
	for(int i = 0; i < ms; i++)
	{
		__IO int y = 0;
		while(y < 4000){y++;}
	}
}
