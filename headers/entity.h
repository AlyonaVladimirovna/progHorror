#pragma once
#include "map.h"

#define ENEMY_COUNT 2
#define TREE_HP 10

enum ENTITY_TYPES {
	ENTITY_tree,
	ENTITY_flower,
	ENTITY_berry
};

enum ENTITYCELLS {
	ENTITYCELL_tree = 'T',
	ENTITYCELL_flower = '*',
	ENTITYCELL_berry = '"'
};

typedef struct {
	enum ENTITY_TYPES type;
	enum ENTITYCELLS cell;
	int hp;
	int x, y;
}StaticEntities;


typedef struct {
	enum ENTITY_TYPES type;
	int x, y;
	int move_cd;
}DynamicEntities;

StaticEntities* generateStaticEntitiesArray(MapStruct* map, int* ptr_len);

void printEntities(const StaticEntities entity_array[], int len, WINDOW* map_area);

void generateDynamicEntity(MapStruct* map, DynamicEntities* entity_array);