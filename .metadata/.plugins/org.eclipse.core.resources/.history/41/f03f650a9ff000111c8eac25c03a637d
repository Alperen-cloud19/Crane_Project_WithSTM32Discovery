#include "TIM.h"

void TIM_BaseInit(TIM_HandleTypeDef_t *TIM_Handle)
{
	TIM_Handle->Instance->PSC = TIM_Handle->Init.Prescaler;
	TIM_Handle->Instance->ARR = TIM_Handle->Init.Period;

	if(TIM_Handle->Init.AutoReloadPreload == TIM_ARPE_ENABLE)
	{
		TIM_Handle->Instance->CR1 |= (0x1U << TIM_CR1_ARPE);
	}
	else
	{
		TIM_Handle->Instance->CR1 &= ~(0x1U << TIM_CR1_ARPE);
	}

	TIM_Handle->Instance->EGR = (0x1U << TIM_EGR_UG);
}

void TIM_PWM_ChannelConfig(TIM_TypeDef_t *TIMx, uint8_t channel)
{
	TIMx->CCMR1 &= (0x00U << )
}
