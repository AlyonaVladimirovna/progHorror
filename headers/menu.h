#pragma once
#include "player.h"
#include <curses.h>


#define MENU_COUNT 11
#define MENU_HORIZONTAL_PADDING 35
#define TIME_MENU_COUNT 4
#define INVENTORY_MENU_COUNT 7


//ID меню
enum MENU {
	MENU_exit,
	MENU_createPlayer,
	MENU_save,
	MENU_load,
	MENU_PlayerCard,
	MENU_time ,
	MENU_inventory ,
	MENU_diary ,
	MENU_logs ,
	MENU_journey ,
	MENU_stats 
};

enum TIME_MENU {
	TIMEMENU_exit,
	TIMEMENU_clock,
	TIMEMENU_skip,
	TIMEMENU_rest

};

enum INVENTORY_MENU {
	INVMENU_show = 1,
	INVMENU_put,
	INVMENU_throw,
	INVMENU_weight,
	INVMENU_search,
	INVMENU_sell
};

void TimeMenuHandle(WINDOW* console, PlayerInstance* Player);

void MenuReturn();

int MenuSelect(WINDOW* console, const char* names_array[], char* name, int last_menuCase, int menu_count, int padding);

void InventoryMenuHandle(WINDOW* console, PlayerInstance* Player, const ItemsDict Item_struct[]);