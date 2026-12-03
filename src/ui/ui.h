#ifndef UI_H
#define UI_H

#include "button.h"

#define MAX_ROWS 10
#define MAX_COLS 10

typedef enum {
	HOME = 0,
	GAME_LIBRARY = 1
} UIStage;

typedef struct {
	Button *buttons[MAX_ROWS][MAX_COLS];
	Button *highlightedButton;
	s16 buttonCount;
} UIElements;

void ui_clearUiElements(UIElements *elements);

#endif
