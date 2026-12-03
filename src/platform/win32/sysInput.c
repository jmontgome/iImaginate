#include "platformInternal.h"
#include "platformKeyMap.h"
#include "../sysInput.h"

PlatformEvent sysInput_pollEvent(Platform *platform) {
    MSG msg;
    if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
        return platform->pendingEvent;
    }

    PlatformEvent none = { .type = PLATFORM_EVENT_NONE };
    return none;
}

LRESULT CALLBACK platform_wndProc(HWND hwnd, UINT msg, WPARAM wParam,
    LPARAM lParam) {
    Platform *platform = (Platform*)GetWindowLongPtr(hwnd, GWLP_USERDATA);

    if (platform == NULL) {
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }

    switch (msg) {
        case WM_PAINT:
        case WM_SIZE:
            platform->pendingEvent.type = PLATFORM_EVENT_REDRAW_NEEDED;
            break;
        case WM_KEYDOWN:
            platform->pendingEvent.type = PLATFORM_KEY_DOWN;
            platform->pendingEvent.key = PlatformKey_FromWin(wParam);
            break;
        case WM_KEYUP:
            platform->pendingEvent.type = PLATFORM_KEY_UP;
            platform->pendingEvent.key = PlatformKey_FromWin(wParam);
            break;
        case WM_CLOSE:
            platform->pendingEvent.type = PLATFORM_EVENT_QUIT;
            break;
        default:
            platform->pendingEvent.type = PLATFORM_EVENT_NONE;
            break;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}