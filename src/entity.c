#include "entity.h"


StaticEntities* generateStaticEntitiesArray(MapStruct* map, int* ptr_len) {
	if (&map == NULL) { printw("Указатель на MapStruct равен NULL"); refresh(); return; }
	
	StaticEntities* entity_array = NULL;
	int len = 0;

	for (int i = 0;i < map->size; i++) {
		for (int j = 0; j < map->size; j++) {
			if (map->map_array[i][j] == CELL_tree) {
				entity_array = realloc(entity_array, (len + 1) * sizeof(StaticEntities));
				entity_array[len].type = ENTITY_tree;
				entity_array[len].cell = ENTITYCELL_tree;
				entity_array[len].x = j;
				entity_array[len].y = i;
				if (map->home_range == 0) entity_array[len].hp = TREE_HP;
				else entity_array[len].hp = TREE_HP * LOOP_DURABILITY_MODIF * map->home_range;
				map->entity_array_pos[i][j] = len;
				len++;
			}
			else if (map->map_array[i][j] == map->biome.cell_empty && (rand() % 100 < map->biome.herb_chance)) {
				entity_array = realloc(entity_array, (len + 1) * sizeof(StaticEntities));
				if (map->biome.id == SWAMP) { entity_array[len].type = ENTITY_berry; entity_array[len].hp = 16; entity_array[len].cell = ENTITYCELL_berry;}
				else { entity_array[len].type = ENTITY_flower; entity_array[len].hp = 6; entity_array[len].cell = ENTITYCELL_flower;}
				entity_array[len].x = j;
				entity_array[len].y = i;
				map->entity_array_pos[i][j] = len;
				len++;
			}
		}
	}
	*ptr_len = len;
	return entity_array;
	
}

void printEntities(const StaticEntities entity_array[], int len, WINDOW* map_area) {
	for (int i = 0; i < len; i++) {
		mvwaddch(map_area, entity_array[i].y, entity_array[i].x, entity_array[i].cell);
	}
	wrefresh(map_area);
}