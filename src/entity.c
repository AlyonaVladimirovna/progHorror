#include "entity.h"
#include "keyboardinput.h"
#include "utils.h"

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

void printDynamicEntities(const DynamicEntities entity_array[], int len, WINDOW* map_area) {
	for (int i = 0; i < len; i++) {
		mvwaddch(map_area, entity_array[i].y, entity_array[i].x, entity_array[i].cell);
	}
	wrefresh(map_area);
}

DynamicEntities* generateDynamicEntitiesArray(MapStruct map, int* ptr_len) {
	if (&map == NULL) { printw("Указатель на MapStruct равен NULL"); refresh(); return; }

	DynamicEntities* entity_array = NULL;
	int len = 0;

	int randX, randY;

	while (len < ENEMY_COUNT + map.home_range) {
		entity_array = realloc(entity_array, (len + 1) * sizeof(DynamicEntities));
		entity_array[len].type = ENTITYCELL_enemy;
		entity_array[len].cell = ENTITYCELL_enemy;
		entity_array[len].hp = ENEMY_DEFAULT_HP + map.home_range * 10;
		entity_array[len].def = ENEMY_DEFAULT_DEF + map.home_range * 5;
		entity_array[len].def = rand()%10 + map.home_range * 2;
		entity_array[len].dodge_chance = rand() % ENEMY_MAX_DODGE_CHANCE;
		GetRandomCoords(&randX, &randY, map);
		entity_array[len].x = randX;
		entity_array[len].y = randY;
		entity_array[len].nextX = entity_array[len].x;
		entity_array[len].nextY = entity_array[len].y;
		entity_array[len].last_move_time = 0;
		len++;
	}

	*ptr_len = len;
	return entity_array;

}

int EnemyEncounter(PlayerInstance* Player, DynamicEntities* Enemy) {
	WINDOW* enemy_area = newwin(15, 30, 0, 0);
	WINDOW* log_area = newwin(3, 30, 16, 0);
	WINDOW* menu_area = newwin(10, 30, 20, 0);
	wprintw(enemy_area, "Тут должен быть спрайт врага");
	wprintw(menu_area, "Атака\nЗащита\nУбежать");
	wrefresh(enemy_area);
	wrefresh(menu_area);
	nodelay(stdscr, FALSE);

	int menu_count = 3;
	int player_choice = 0;
	int key;
	int previous_coordY = 0;
	int damage, enemy_damage;
	int isShielded = 0;

	while (1) {
		if (Enemy->hp <= 0) {
			W_EraseRefresh(enemy_area);
			W_EraseRefresh(log_area);
			W_EraseRefresh(menu_area);
			wprintw(enemy_area, "Вы победили! Нажмите любую кавиш чтобы вернуться на карту.");
			Player->gold += STANDART_GOLD_DROP;
			wrefresh(enemy_area);
			getch();
			delwin(enemy_area);
			delwin(menu_area);
			delwin(log_area);
			return 1;
		};
		if (Player->hp <= 0) {
			W_EraseRefresh(enemy_area);
			W_EraseRefresh(log_area);
			W_EraseRefresh(menu_area);
			wprintw(enemy_area, "Вы проиграли! Нажмите любую кавиш чтобы вернуться на карту.");
			wrefresh(enemy_area);
			getch();
			delwin(enemy_area);
			delwin(menu_area);
			delwin(log_area);
			return -1;
		};

		mvwprintw(menu_area, previous_coordY, 10, "<-");
		wrefresh(menu_area);
		while ((key = EnemyEncounterKeyboardHandler()) != ENTER) {
			player_choice = player_choice + key;
			if (player_choice < 0) player_choice = menu_count - 1;
			if (player_choice > menu_count - 1) player_choice = 0;
			if (key) {
				mvwprintw(menu_area, previous_coordY, 10, "  ");
				previous_coordY = player_choice;
				mvwprintw(menu_area, previous_coordY, 10, "<-");
			}
			wrefresh(menu_area);
		}

		switch (player_choice) {
		case 0:

			if (rand() % 100 < Enemy->dodge_chance)  PrintLog(log_area, "Противник уклонился!");
			else {
				if (rand() % 100 < Player->crit) {
					damage = (Player->attack * 2 - Enemy->def / 2 > 0) ? (Player->attack * 2 - Enemy->def / 2) : 1;
					PrintLog(log_area, "Крит! Вы нанесли %d урона.", damage);
					Enemy->hp -= damage;
				}
				else {
					damage = (Player->attack - Enemy->def / 2 > 0) ? (Player->attack - Enemy->def / 2) : 1;
					PrintLog(log_area, "Вы нанесли %d урона!", damage);
					Enemy->hp -= damage;
				}
			}
			break;

		case 1:
			isShielded = 1;
			PrintLog(log_area, "Вы подняли щит!");
			break;
		case 2:
			if (rand() % 100 < FLEE_CHANCE) {
				W_EraseRefresh(enemy_area);
				W_EraseRefresh(log_area);
				W_EraseRefresh(menu_area);
				wprintw(enemy_area, "Вы сбежали!! Нажмите любую кавиш чтобы вернуться на карту.");
				wrefresh(enemy_area);
				getch();
				delwin(enemy_area);
				delwin(menu_area);
				delwin(log_area);
				return 0;
			}
			else PrintLog(log_area, "Сбежать не удалось!");
		}
		napms(500);
		enemy_damage = (Enemy->atk - (Player->defence / 2 + isShielded * 5) > 0) ? (Enemy->atk - (Player->defence / 2 + isShielded * 5)) : 1;
		isShielded = 0;
		PrintLog(log_area, "Вам нанесли %d урона!", enemy_damage);
		Player->hp -= enemy_damage;
	}
}

void RemoveEnemy(DynamicEntities** enemy_array, int* len, int index) {
	if (index < 0 || index >= *len) {
		return;
	}

	for (int i = index; i < *len - 1; i++) {
		(*enemy_array)[i] = (*enemy_array)[i + 1];
	}

	(*len)--;

	DynamicEntities* temp = realloc(
		*enemy_array,
		sizeof(DynamicEntities) * (*len)
	);

	if (temp != NULL || *len == 0) {
		*enemy_array = temp;
	}
}

int IsPleyerOnEnemy(PlayerInstance* Player, DynamicEntities enemy_array[], int len) {
	for (int i = 0; i < len; i++) {
		if (Player->coordX == enemy_array[i].x && Player->coordY == enemy_array[i].y) return i;
	}
	return -1;
}