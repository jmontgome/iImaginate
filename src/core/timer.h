#ifndef TIMER_H
#define TIMER_H

#include "../global.h"
#include "../platform/time.h"

u64 timer_setDeadline(u64 durationMicros);

bool timer_hasElapsed(u64 deadline);

s64 timer_remainingMicros(u64 deadline);

#endif