#ifndef PLATFORM_H__
#define PLATFORM_H__

#include "stm32f0xx.h"
#include <stdbool.h>
#include <stdint.h>

#define SYSTICK_IN_US (48000000 / 1000000)
#define SYSTICK_IN_MS (48000000 / 1000)

#define PIN_SET_(x, y) x->BSRR = (1 << y)
#define PIN_RST_(x, y) x->BSRR = ((uint32_t)((1 << y))) << 16
#define PIN_WR_(x, y, v) x->BSRR = ((uint32_t)((1 << y))) << ((!(v)) * 16)
#define PIN_GET_(x, y) !!(x->IDR & (1 << y))
#define PIN_GET_ODR_(x, y) !!(x->ODR & (1 << y))

#define PIN_SET(x) x##_Port->BSRR = x##_Pin
#define PIN_RST(x) x##_Port->BSRR = ((uint32_t)(x##_Pin)) << 16
#define PIN_WR(x, v) x##_Port->BSRR = ((uint32_t)(x##_Pin)) << ((!(v)) * 16)
#define PIN_GET(x) !!(x##_Port->IDR & x##_Pin)
#define PIN_GET_ODR(x) !!(x##_Port->ODR & x##_Pin)

#define CHRG_IS_STBY() (!(PIN_GET_(GPIOA, 7)))
#define CHRG_IS_CHRG() (!(PIN_GET_(GPIOA, 10)))

#define PWR_9V(v) PIN_WR_(GPIOA, 2, v)
#define PWR_FET(v) PIN_WR_(GPIOA, 3, v)

static inline void adc_init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);

	ADC_DeInit(ADC1);

	ADC_InitTypeDef ADC_InitStructure;
	ADC_StructInit(&ADC_InitStructure);
	ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;						// 12-bit resolution
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;							// Single conversion mode
	ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None; // Software trigger
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;						// Right-aligned data
	ADC_InitStructure.ADC_ScanDirection = ADC_ScanDirection_Upward;				// Scan from channel 0 upward

	ADC_Init(ADC1, &ADC_InitStructure);

	ADC_ChannelConfig(ADC1, ADC_Channel_1, ADC_SampleTime_55_5Cycles);

	ADC_GetCalibrationFactor(ADC1);

	ADC_Cmd(ADC1, ENABLE);

	while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_ADRDY))
		;
}

static inline uint16_t adc_read_vbat(void)
{
	ADC_StartOfConversion(ADC1);
	while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET)
		;
	return ((uint32_t)ADC_GetConversionValue(ADC1) * 825) >> 9; // mV
}

static inline uint32_t map_u32(uint32_t x, uint32_t in_min, uint32_t in_max, uint32_t out_min, uint32_t out_max)
{
	if(x < in_min) x = in_min;
	if(x > in_max) x = in_max;
	return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void delay_ms(volatile uint32_t delay_ms);

extern volatile uint32_t system_time_ms;

#endif // PLATFORM_H__