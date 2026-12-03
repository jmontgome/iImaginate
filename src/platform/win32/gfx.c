#include "../gfx.h"
#include "platformInternal.h"
#include "../../ui/ui_screens.h"

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

u16 gfx_createWindow(Platform *platform) {
    WNDCLASSEX wc = { 0 };
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = platform_wndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = "iImaginateWindowClass";
    RegisterClassEx(&wc);

    platform->hwnd = CreateWindowEx(
        0, 
        "iImaginateWindowClass", 
        "iImaginate",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 
        WINDOW_WIDTH,
         WINDOW_HEIGHT,
        NULL, NULL, 
        wc.hInstance, 
        NULL
    );

    SetWindowLongPtr(platform->hwnd, 
        GWLP_USERDATA, 
        (LONG_PTR)platform);
    ShowWindow(platform->hwnd, SW_SHOW);

    return 0;
}

void gfx_render(Platform *platform, AppState *appState,
    PlatformEvent event) {
    
    u16 internalRedraw = 0;
    if (appState->stageWasChanged == 1) {
        appState->stageWasChanged = 0;
        //Clean current UI Elements
        ui_clearUiElements(&appState->uiElements);

        if (appState->uiStage == HOME) {
            printf("Home screen...\n");
            home_draw(appState);
        }
        else if (appState->uiStage == GAME_LIBRARY) {
            printf("Game library...\n");
            gamelibrary_draw(appState);
        }
        internalRedraw = 1;
    }

    if (event.type == PLATFORM_EVENT_REDRAW_NEEDED || internalRedraw == 1) {
        HDC hdc = GetDC(platform->hwnd);

        RECT rect;
        GetClientRect(platform->hwnd, &rect);
        FillRect(hdc, &rect, (HBRUSH)(COLOR_WINDOW + 1));

        for (int row = 0; row < MAX_ROWS; row++) {
            for (int col = 0; col < MAX_COLS; col++) {
                Button *button = appState->uiElements.buttons[row][col];
                Rectangle(hdc, button->x, button->y,
                    button->x + button->width,
                    button->y + button->height);
                TextOut(hdc, button->x + 10, button->y + (button->height / 2) + 5,
                    button->textLabel, strLen(button->textLabel));
            }
        }

        ReleaseDC(platform->hwnd, hdc);
    }
}

void gfx_cleanupAndDestroy(Platform *platform) {
    DestroyWindow(platform->hwnd);
}