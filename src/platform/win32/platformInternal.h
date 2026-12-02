#ifndef PLATFORM_INTERNAL_H
#define PLATFORM_INTERNAL_H

#include <Windows.h>
#include <winuser.h>

#include "../../global.h"
#include "../platform.h"

struct Platform {
    HWND hwnd;
    PlatformEvent pendingEvent;
};

LRESULT CALLBACK platform_wndProc(HWND hwnd, UINT msg, WPARAM wParam,
    LPARAM lParam);

#endif