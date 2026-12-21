#include "platform.h"
#include "prof.h"
#include "step.h"

volatile uint32_t system_time_ms = 0;

void delay_ms(volatile uint32_t delay_ms)
{
	volatile uint32_t start = 0;
	int32_t mark_prev = 0;
	prof_mark(&mark_prev);
	const uint32_t time_limit = delay_ms * SYSTICK_IN_MS;
	for(;;)
	{
		start += (uint32_t)prof_mark(&mark_prev);
		if(start >= time_limit) return;
	}
}

int main(void)
{
	prof_init();

	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA | RCC_AHBPeriph_GPIOB | RCC_AHBPeriph_GPIOF, ENABLE);
	// RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1 | RCC_APB2Periph_TIM16, ENABLE);
	// RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM14, ENABLE);

	// GPIO_PinAFConfig(GPIOA, GPIO_PinSource4, GPIO_AF_4);
	// // GPIO_PinAFConfig(GPIOA, GPIO_PinSource6, GPIO_AF_2);
	// GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_2);

	adc_init();
	step_init();

	static int32_t prev_systick = 0;
	prof_mark(&prev_systick);
	while(1)
	{
		uint32_t time_diff_systick = (uint32_t)prof_mark(&prev_systick);

		static uint32_t remain_systick_us_prev = 0, remain_systick_ms_prev = 0;
		uint32_t diff_us = (time_diff_systick + remain_systick_us_prev) / (SYSTICK_IN_US);
		remain_systick_us_prev = (time_diff_systick + remain_systick_us_prev) % SYSTICK_IN_US;
		(void)diff_us;

		uint32_t diff_ms = (time_diff_systick + remain_systick_ms_prev) / (SYSTICK_IN_MS);
		remain_systick_ms_prev = (time_diff_systick + remain_systick_ms_prev) % SYSTICK_IN_MS;

		system_time_ms += diff_ms;

		step_poll(diff_ms);
	}
}