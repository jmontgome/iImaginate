#include "game_library.h"

void gamelibrary_draw(AppState *appState) {
    Button *button = ui_createButton(20,
        20, 1, 150, 40, "Play a Game!");

    appState->uiElements.buttons[0][0] = button;
    appState->uiElements.buttonCount = 1;
}