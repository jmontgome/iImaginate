#include "inputWrapper.h"
#include "platformKey.h"

void inputWrapper_processEvent(PlatformEvent event, AppState *appState) {
    if (event.type == PLATFORM_KEY_DOWN) {
        switch (event.key) {
            case PLATFORM_KEY_UNKNOWN: {
                break;
            }
            case PLATFORM_KEY_ESCAPE: {
                appState->shutdownReady = 1;
                break;
            }
            case PLATFORM_KEY_1: {
                appState_changeUiStage(appState, HOME);
                break;
            }
            case PLATFORM_KEY_2: {
                appState_changeUiStage(appState, GAME_LIBRARY);
                break;
            }
            default:
                printf("Key: %d\n", event.key);
        }
    }
}