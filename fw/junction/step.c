#include "step.h"
#include "platform.h"

#define EN_DEACT() PIN_SET_(GPIOA, 5)
#define EN_ACT() PIN_RST_(GPIOA, 5)
#define SLEEP_DEACT() PIN_SET_(GPIOF, 0)
#define SLEEP_ACT() PIN_RST_(GPIOF, 0)

#define STEP_HIGH() PIN_SET_(GPIOA, 9)
#define STEP_LOW() PIN_RST_(GPIOA, 9)
#define DIR_FWD() PIN_SET_(GPIOA, 10)
#define DIR_REV() PIN_RST_(GPIOA, 10)

#define WAKEUP_DELAY_MS 2
#define STEP_MS 5 // 2x - 1step

typedef enum
{
	STATE_SLEEP = 0,
	STATE_WAKEUP,
	STATE_STEP_HIGH,
	STATE_STEP_LOW
} step_state_t;

volatile int32_t delta_move = 0;
static step_state_t state = STATE_SLEEP;
static uint32_t timer_ms = 0;

void step_move(int32_t steps) { delta_move = steps; }

void step_init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure = {0};
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_9 | GPIO_Pin_10; // EN, STEP, DIR
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0; // SLEEP+RESET
	GPIO_Init(GPIOF, &GPIO_InitStructure);

	STEP_LOW();
	DIR_REV();
	SLEEP_ACT();
	EN_DEACT();

	state = STATE_SLEEP;
}

void step_poll(uint32_t diff_ms)
{
	switch(state)
	{
	default:
	case STATE_SLEEP:
		if(delta_move != 0)
		{
			if(delta_move > 0)
			{
				DIR_FWD();
			}
			else
			{
				DIR_REV();
			}

			SLEEP_DEACT();
			EN_ACT();
			timer_ms = 0;
			state = STATE_WAKEUP;
		}
		break;

	case STATE_WAKEUP:
		timer_ms += diff_ms;
		if(timer_ms >= WAKEUP_DELAY_MS)
		{
			timer_ms = 0;
			state = STATE_STEP_HIGH;
		}
		break;

	case STATE_STEP_HIGH:
		if(delta_move == 0) // cancelled
		{
			STEP_LOW();
			EN_DEACT();
			SLEEP_ACT();
			state = STATE_SLEEP;
			break;
		}

		STEP_HIGH();
		timer_ms += diff_ms;
		if(timer_ms >= STEP_MS)
		{
			timer_ms = 0;
			state = STATE_STEP_LOW;
		}
		break;

	case STATE_STEP_LOW:
		STEP_LOW();
		timer_ms += diff_ms;
		if(timer_ms >= STEP_MS)
		{
			timer_ms = 0;

			if(delta_move > 0)
			{
				delta_move--;
			}
			else if(delta_move < 0)
			{
				delta_move++;
			}

			if(delta_move != 0)
			{
				if(delta_move > 0) // dir changed online
					DIR_FWD();
				else
					DIR_REV();

				state = STATE_STEP_HIGH;
			}
			else // done
			{
				EN_DEACT();
				SLEEP_ACT();
				state = STATE_SLEEP;
			}
		}
		break;
	}
}