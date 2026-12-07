#ifndef RAILCOM_H__
#define RAILCOM_H__

#include <stdbool.h>
#include <stdint.h>

// coder
void railcom_prepare_ch1(volatile uint8_t array[2], uint8_t ID, uint8_t data);
void railcom_prepare_ch2(volatile uint8_t array[8], uint8_t ID, uint8_t data);

// decoder
void railcom_decode(uint8_t *array, uint8_t size);

extern bool railcom_is_pending(void);
extern uint8_t railcom_coder_app(volatile uint8_t array[8]);
extern void railcom_ack_req(void);

// decoder

#endif // RAILCOM_H__