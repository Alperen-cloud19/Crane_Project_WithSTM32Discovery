#include "stm32f407xx.h"
#include <stdint.h>

__IO uint32_t pclk1 = 0;
__IO uint32_t pclk2 = 0;

static void GPIO_LedConfig();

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
	while(1)
	{
		GPIO_TogglePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);
		for(int i = 0; i < 1000000; i++)
		{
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
