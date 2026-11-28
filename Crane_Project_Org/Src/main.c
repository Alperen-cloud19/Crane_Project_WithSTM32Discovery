#include "RCC.h"
#include <stdint.h>

__IO uint32_t pclk1 = 0;
__IO uint32_t pclk2 = 0;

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
	for(;;);
}
