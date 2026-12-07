#include "railcom.h"

static bool ch1_pending = true;
static bool ch2_pending = true;

void railcom_ack_req(void)
{
	ch1_pending = ch2_pending = true;
}

bool railcom_is_pending(void)
{
	return ch1_pending || ch2_pending;
}

uint8_t railcom_coder_app(volatile uint8_t array[8])
{
	if(ch1_pending || ch2_pending) railcom_prepare_ch1(array, 0, 0);
	if(ch2_pending) railcom_prepare_ch2(array, 0, 0);
	if(ch2_pending) return 8;
	if(ch1_pending) return 2;
	return 0;
}