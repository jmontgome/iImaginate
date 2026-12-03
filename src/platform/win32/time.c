#include <Windows.h>
#include <minwindef.h>
#include <profileapi.h>
#include <winnt.h>

#include "../time.h"

static LARGE_INTEGER lpFrequency;

u64 time_getTimeMicros(void) {
    if (lpFrequency.QuadPart == 0) {
        QueryPerformanceFrequency(&lpFrequency);
    }
    LARGE_INTEGER currentTick;
    QueryPerformanceCounter(&currentTick);
    u64 wholeSeconds = currentTick.QuadPart / lpFrequency.QuadPart;
    u64 remainderTicks = currentTick.QuadPart % lpFrequency.QuadPart;
    u64 microseconds = (wholeSeconds * 1000000) + (remainderTicks * 1000000) / lpFrequency.QuadPart;
    return microseconds;
}

void time_sleepMs(u32 ms) {
    Sleep(ms);
}