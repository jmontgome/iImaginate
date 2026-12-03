#include <stdlib.h>

#include "ui.h"

void ui_clearUiElements(UIElements *ui) {
	for (int row = 0; row < MAX_ROWS; row++) {
		for (int col = 0; col < MAX_COLS; col++) {
			free(ui->buttons[row][col]);
			ui->buttons[row][col] = NULL;
		}
	}
	ui->buttonCount = 0;
}
