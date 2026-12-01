#pragma once
#include "inventory.h"
#include "consoleinput.h"
#include <Windows.h>

#define MAX_PLAYER_NAME 33
#define MAX_PLAYER_HP 100
#define MAX_PLAYER_STAMINA 100
#define DEFAULT_GOLD 10
#define START_DAY 1
#define START_HOUR 8
#define START_ATTACK 5
#define START_DEFENCE 5
#define START_CRIT 50

typedef struct {
	char name[MAX_PLAYER_NAME];
	int coordX, coordY;
	ItemStack inventory[INVENTORY_SLOTS];
	int hp, max_hp;
	int stamina, max_stamina;
	int attack, defence, crit;
	int gold;
	int current_day;
	int current_hour;
}PlayerInstance;

PlayerInstance* CreatePlayer(ItemsDict Item_struct[], int DoRandInventory);

void PrintPlayerCard(PlayerInstance* ptr_player, ItemsDict Item_struct[]);

int AddToInventory(int item_id, PlayerInstance* Player, const ItemsDict Item_struct[]);
