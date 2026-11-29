#include "colors.h"
#include <curses.h>

void InitColorpairsMap() {
	start_color();
	init_color(COLOR_GRAY, 300, 300, 500);
	init_pair(MAP_TREEDAMAGED, COLOR_GRAY, COLOR_BLACK);
};