#include "timer.h"

u64 timer_setDeadline(u64 durationMicros) {
    u64 timeMicros = time_getTimeMicros();
    u64 ret = timeMicros + durationMicros;
    return ret;
}

bool timer_hasElapsed(u64 deadline) {
    u64 timeMicros = time_getTimeMicros();
    return timeMicros >= deadline;
}

s64 timer_remainingMicros(u64 deadline) {
    u64 timeMicros = time_getTimeMicros();
    return (s64)deadline - (s64)timeMicros;
}