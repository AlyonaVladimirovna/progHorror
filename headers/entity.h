#pragma once
#include "map.h"

#define ENEMY_COUNT 2
#define TREE_HP 10
#define ENEMY_DEFAULT_HP 25
#define ENEMY_DEFAULT_DEF 10
#define ENEMY_MOVE_COOLDOWN 2000
#define ENEMY_MAX_DODGE_CHANCE 21
#define FLEE_CHANCE 20
#define STANDART_GOLD_DROP 10

enum ENTITY_TYPES {
	ENTITY_tree,
	ENTITY_flower,
	ENTITY_berry,
	ENTITY_enemy
};

enum ENTITYCELLS {
	ENTITYCELL_tree = 'T',
	ENTITYCELL_flower = '*',
	ENTITYCELL_berry = '"',
	ENTITYCELL_enemy = 'E'
};

typedef struct {
	enum ENTITY_TYPES type;
	enum ENTITYCELLS cell;
	int hp;
	int x, y;
}StaticEntities;


typedef struct {
	enum ENTITY_TYPES type;
	enum ENTITYCELLS cell;
	int hp, def, dodge_chance, atk;
	int x, y, nextX, nextY;
	ULONGLONG last_move_time;
}DynamicEntities;

StaticEntities* generateStaticEntitiesArray(MapStruct* map, int* ptr_len);

void printEntities(const StaticEntities entity_array[], int len, WINDOW* map_area);

void printDynamicEntities(const DynamicEntities entity_array[], int len, WINDOW* map_area);

DynamicEntities* generateDynamicEntitiesArray(MapStruct map, int* ptr_len);

void RemoveEnemy(DynamicEntities** enemy_array, int* len, int index);

int EnemyEncounter(PlayerInstance* Player, DynamicEntities* Enemy);

int IsPleyerOnEnemy(PlayerInstance* Player, DynamicEntities enemy_array[], int len);