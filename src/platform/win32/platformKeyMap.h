#ifndef PLATFORM_KEY_MAP
#define PLATFORM_KEY_MAP

#include <windows.h>
#include <winuser.h>

#include "../../global.h"
#include "../platformKey.h"

static PlatformKey PlatformKey_FromWin(WPARAM vkCode) {
    printf("%llu\r\n", vkCode);
    switch (vkCode) {
        case VK_ESCAPE:
            return PLATFORM_KEY_ESCAPE;
        case 0x31:
            return PLATFORM_KEY_1;
        case 0x32:
            return PLATFORM_KEY_2;
        case VK_LEFT:
            return PLATFORM_KEY_ARROW_LEFT;
        case VK_RIGHT:
            return PLATFORM_KEY_ARROW_RIGHT;
        case VK_UP:
            return PLATFORM_KEY_ARROW_UP;
        case VK_DOWN:
            return PLATFORM_KEY_ARROW_DOWN;
        case VK_RETURN:
            return PLATFORM_KEY_ENTER;
        default:
            return PLATFORM_KEY_UNKNOWN;
    }
}

#endif