#include "home.h"

void home_draw(AppState *appState) {
    Button *welcomeBtn = ui_createButton(20, 20, 1, 
        150, 40, "Welcome!");
    
        appState->uiElements.buttons[0][0] = welcomeBtn;
        appState->uiElements.buttonCount = 1;
}