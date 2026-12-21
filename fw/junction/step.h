#ifndef STEP_H__
#define STEP_H__

#include <stdint.h>

void step_move(int32_t steps);

void step_init(void);
void step_poll(uint32_t diff_ms);

#endif // STEP_H__