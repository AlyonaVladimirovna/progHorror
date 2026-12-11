#include "map.h"
#include "keyboardinput.h"
#include "entity.h"
#include "utils.h"
#include "colors.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>



void RandBiome(MapStruct* map) {
	BiomeStruct Woods = {
	.id = WOODS,
	.name = "Лес",
	.obstruction_chance = 20,
	.herb_chance = 5,
	.stamina_rate = 1,
	.gold_rate = 1,
	.cell_empty = CELL_default_empty
	};

	BiomeStruct Swamp = {
	.id = SWAMP,
	.name = "Топь",
	.obstruction_chance = 25,
	.herb_chance = 15,
	.stamina_rate = 2,
	.gold_rate = 2,
	.cell_empty = CELL_swamp_empty
	};

	BiomeStruct Sparse = {
	.id = SPARSE,
	.name = "Редколесье",
	.obstruction_chance = 10,
	.herb_chance = 8,
	.stamina_rate = 1,
	.gold_rate = 1,
	.cell_empty = CELL_default_empty
	};

	const BiomeStruct Sequoia = {
	.id = SEQUOIA,
	.name = "Секвойи",
	.obstruction_chance = 10,
	.herb_chance = 10,
	.stamina_rate = 1,
	.gold_rate = 2,
	.cell_empty = CELL_default_empty
	};
	int instance = rand() % BIOME_COUNT;
	switch (instance) {
	case WOODS: map->biome = Woods; return;
	case SWAMP: map->biome = Swamp; return;
	case SPARSE: map->biome = Sparse; return;
	case SEQUOIA: map->biome = Sequoia; return;
	default: map->biome = Woods;
	}
}



void update_areas(WINDOW* map_area, WINDOW* info_area) {
	wnoutrefresh(map_area);
	wnoutrefresh(info_area);
	doupdate();
}

void FillMap(MapStruct* map) {
	if (map->biome.id < WOODS || map->biome.id > BIOME_COUNT - 1) {
		printw("Биом не задан!\n"); refresh(); napms(1000); return;
	}

	if (map->biome.id == SEQUOIA) {
		for (int i = 0; i < map->size; i++) {
			for (int j = 0; j < map->size; j++) {
				map->entity_array_pos[i][j] = -1;
				if (map->map_array[i][j] == CELL_tree) continue;
				int isObstruction = rand() % 100;
				if (isObstruction < map->biome.obstruction_chance) {
					map->map_array[i][j] = CELL_tree;
					if (i + 1 < map->size) map->map_array[i + 1][j] = CELL_tree;
					if (j + 1 < map->size) map->map_array[i][j + 1] = CELL_tree;
					if (i + 1 < map->size && j + 1 < map->size) map->map_array[i + 1][j + 1] = CELL_tree;
				}
				else map->map_array[i][j] = map->biome.cell_empty;
				
			}
		}
	}

	else {
		for (int i = 0; i < map->size; i++) {
			for (int j = 0; j < map->size; j++) {
				map->entity_array_pos[i][j] = -1;
				int isObstruction = rand() % 100;
				if (isObstruction < map->biome.obstruction_chance) map->map_array[i][j] = CELL_tree;
				else map->map_array[i][j] = map->biome.cell_empty;
				
			}
		}
	}
	map->map_array[rand() % map->size][rand() % map->size] = CELL_campfire;
}



void GenerateMap(MapStruct* map) {
	if (map == NULL) { printw("Указатель на MapStruct равен NULL"); refresh(); return; }
	map->size = rand() % 25 + 5;
	map->map_array = (char**)malloc(map->size * sizeof(char*));
	map->entity_array_pos = (int**)malloc(map->size * sizeof(int*));
	for (int i = 0; i < map->size; i++) {
		map->map_array[i] = (char*)malloc(map->size * sizeof(char));
		map->entity_array_pos[i] = (int*)malloc(map->size * sizeof(int));
	}
	RandBiome(map);
	FillMap(map);
}

void DeleteMap(MapStruct* map) {
	for (int i = 0; i < map->size; i++) {
		free(map->map_array[i]);
		free(map->entity_array_pos[i]);
		wprintw(stdscr, "[map] Память по адресу %p освобождена\n[entity_pos] Память по адресу %p освобождена\n", &map->map_array[i], &map->entity_array_pos[i]);
		wrefresh(stdscr);
		napms(100);
	}
	free(map->map_array);
	wprintw(stdscr, "[map] Память по адресу %p освобождена\n[entity_pos] Память по адресу %p освобождена\n", &map->map_array, &map->entity_array_pos);
	wrefresh(stdscr);
}

void PrintMap(MapStruct map, int sleep, WINDOW* map_area) {
	for (int i = 0; i < map.size; i++) {
		for (int j = 0; j < map.size; j++)
		{
			mvwaddch(map_area, i, j, map.map_array[i][j]);
		}
		wrefresh(map_area);
	}
}

void GetRandomCoords(int* ptr_x, int* ptr_y, MapStruct map) {
	do {
		*ptr_x = rand() % map.size;
		* ptr_y = rand() % map.size;
	} while (map.map_array[*ptr_y][*ptr_x] == CELL_tree);
}

void PrintBottomBar(MapStruct map, PlayerInstance Player, WINDOW* info_area, int isMapSaved) {
	W_EraseRefresh(info_area);
	wprintw(info_area, "Здоровье: %d/%d\nВыносливость: %d/%d\nЗолото: %d\nВремя: %d:00\nДальность от дома: %d\nБиом: %s\n", \
		Player.hp, Player.max_hp, Player.stamina, Player.max_stamina, Player.gold, Player.current_hour, map.home_range, map.biome.name);
	if (isMapSaved) wprintw(info_area, "Карта записана!\n");
	else wprintw(info_area, "M - Записать карту\n");
	wprintw(info_area, "Q - Выход у костра (^)");
}

void JourneyResume(PlayerInstance* Player, MapStruct* Map) {
	FILE* diary = fopen("files/diary.txt", "a");
	if (diary == NULL) { printw("Не удалось открыть файл дневника\n"); return; }
	fprintf(diary, "\n===Сводка приключения===\n");
	fprintf(diary, "Имя: %s\nДальность: %d\nВремя: %d День %d:00\nРесурсов добыто: %d\nМонстров побеждено: %d\n",\
	Player->name, Map->home_range, Player->current_day, Player->current_hour, Player->stat.res_count, Player->stat.defeated_enemies);
	fprintf(diary, "---------\n");
	fclose(diary);
}


void Journey(PlayerInstance* ptr_Player, const ItemsDict Item_struct[]) {
	InitColorpairsMap();
	ULONGLONG current_time = GetTickCount64();
	time_t loop_start_time, loop_end_time, journey_start, journey_end;
	if (ptr_Player == NULL) { printw("Указатель на PlayerInstance равен NULL"); return; }
	
	MapStruct map;
	GenerateMap(&map);
	if (&map == NULL) { printw("Указатель на MapStruct равен NULL"); return; }
	int entity_count;
	int enemy_count;
	WINDOW* info_area = newwin(INFO_AREA_Y_SIZE, INFO_AREA_X_SIZE, 0, map.size + 3);
	WINDOW* map_area = newwin(map.size, map.size, 0, 0);
	WINDOW* log_area = newwin(5, INFO_AREA_X_SIZE+1, INFO_AREA_Y_SIZE + 1, map.size + 3);
	nodelay(stdscr, TRUE);
	map.isMapWithPortal = 0;
	map.loop_count = 0;
	map.home_range = 0;
	int next_x, next_y, key;
	int isMapSavedForLoop = 0;
	int encounter;
	int res_count = 0;
	int defeated_enemy_count = 0;
	int entity_pos;
	int dir, randenemy;
	StaticEntities* entity_array = generateStaticEntitiesArray(&map, &entity_count);
	DynamicEntities* enemy_array = generateDynamicEntitiesArray(map, &enemy_count);


	GetRandomCoords(&next_x, &next_y, map);
	ptr_Player->coordX = next_x;
	ptr_Player->coordY = next_y;

	PrintMap(map, 50, map_area);
	PrintBottomBar(map, *ptr_Player, info_area, isMapSavedForLoop);
	printEntities(entity_array, entity_count, map_area);
	printDynamicEntities(enemy_array, enemy_count, map_area);
	mvwprintw(map_area, ptr_Player->coordY, ptr_Player->coordX, "%c", CELL_player);
	update_areas(map_area, info_area);

	journey_start = time(NULL);
	loop_start_time = time(NULL);
	while (!((key = JourneyKeyboardHandler(&next_x, &next_y)) == LOW_Q && map.map_array[ptr_Player->coordY][ptr_Player->coordX] == CELL_campfire)) {

		if (ptr_Player->stamina <= 0 || ptr_Player->current_hour == 2) {
			journey_end = time(NULL);
			ptr_Player->stat.time_sum += difftime( journey_end, journey_start);
			if (map.home_range > ptr_Player->stat.max_range) ptr_Player->stat.max_range = map.home_range;
			JourneyResume(ptr_Player, &map);
			delwin(map_area);
			delwin(info_area);
			delwin(log_area);
			EraseRefresh();
			ptr_Player->gold = ptr_Player->gold / 2;
			printw("Вы упали в обморок! Вас спасли, но забрали половину золота (%d)\n", ptr_Player->gold);
			ptr_Player->stamina = ptr_Player->max_stamina;
			ptr_Player->hp = ptr_Player->max_hp;
			free(entity_array);
			free(enemy_array);
			DeleteMap(&map);
			nodelay(stdscr, FALSE);
			return;
		}
		

		for (int i = 0; i < enemy_count; i++) {
			randenemy = i; //Уже не рандомный, но мне лень переписывать везде переменные
			dir = rand() % 4;
			if (current_time - enemy_array[randenemy].last_move_time > ENEMY_MOVE_COOLDOWN) {
				if (dir == RIGHT) enemy_array[randenemy].nextX += 1;
				if (dir == LEFT) enemy_array[randenemy].nextX -= 1;
				if (dir == DOWN) enemy_array[randenemy].nextY += 1;
				if (dir == UP) enemy_array[randenemy].nextY -= 1;
				if ((enemy_array[randenemy].nextX < map.size) && (enemy_array[randenemy].nextX > 0) && (enemy_array[randenemy].nextY < map.size) && (enemy_array[randenemy].nextY > 0)) {
					if (map.map_array[enemy_array[randenemy].nextY][enemy_array[randenemy].nextX] != CELL_tree) {
						if (enemy_array[randenemy].x == ptr_Player->coordX && enemy_array[randenemy].y == ptr_Player->coordY)
							mvwprintw(map_area, enemy_array[randenemy].y, enemy_array[randenemy].x, "%c", CELL_player);
						else mvwprintw(map_area, enemy_array[randenemy].y, enemy_array[randenemy].x, "%c", map.map_array[enemy_array[randenemy].y][enemy_array[randenemy].x]);
						enemy_array[randenemy].x = enemy_array[randenemy].nextX;
						enemy_array[randenemy].y = enemy_array[randenemy].nextY;
						mvwprintw(map_area, enemy_array[randenemy].y, enemy_array[randenemy].x, "%c", enemy_array[randenemy].cell);
						enemy_array[randenemy].last_move_time = GetTickCount64();
					}
				}
				else {
					enemy_array[randenemy].nextX = enemy_array[randenemy].x;
					enemy_array[randenemy].nextY = enemy_array[randenemy].y;
				}
				wrefresh(map_area);
			}
		}


		if (key != NULL) {

			if (next_y < 0) { next_y = map.size - 1; map.loop_count++; }
			else if (next_y > map.size - 1) {
				next_y = 0; map.loop_count++;
			}
			if (next_x > map.size - 1) {
				next_x = 0; map.loop_count++;
			}
			else if (next_x < 0) { next_x = map.size - 1; map.loop_count++; }


			if ((entity_pos = map.entity_array_pos[next_y][next_x]) != -1) {
				if (entity_array[entity_pos].type == ENTITY_flower || entity_array[entity_pos].type == ENTITY_berry) {
					if (ptr_Player->hp + entity_array[entity_pos].hp > ptr_Player->max_hp)
						ptr_Player->hp = ptr_Player->max_hp;
					else ptr_Player->hp += entity_array[entity_pos].hp;
					if (ptr_Player->stamina + entity_array[entity_pos].hp / 2 > ptr_Player->max_stamina)
						ptr_Player->stamina = ptr_Player->max_stamina;
					else ptr_Player->stamina += entity_array[entity_pos].hp / 2;
					map.entity_array_pos[next_y][next_x] = -1; 
					PrintLog(log_area, "Вы восстановили %d hp и %d выносливости!", entity_array[entity_pos].hp, entity_array[entity_pos].hp / 2);
					ptr_Player->stat.herb_count++;
					
				}
				else {
					entity_array[entity_pos].hp = entity_array[entity_pos].hp - ptr_Player->attack;
					ptr_Player->stamina -= 2;
					wattron(map_area,COLOR_PAIR(MAP_TREEDAMAGED));
					mvwaddch(map_area, entity_array[entity_pos].y, entity_array[entity_pos].x, entity_array[entity_pos].cell);
					wrefresh(map_area);
					napms(100);
					wattroff(map_area, COLOR_PAIR(MAP_TREEDAMAGED));
					mvwaddch(map_area, entity_array[entity_pos].y, entity_array[entity_pos].x, entity_array[entity_pos].cell);
					PrintLog(log_area, "Нанесено %d урона дереву", ptr_Player->attack);
					if (entity_array[entity_pos].hp <= 0) {
						mvwaddch(map_area, entity_array[entity_pos].y, entity_array[entity_pos].x, map.biome.cell_empty);
						wrefresh(map_area);
						if (AddToInventory(Item_struct[WOOD].id, ptr_Player, Item_struct) != -1)
						{
							PrintLog(log_area, "Вы разрубили дерево! [%s] добавлено в инвентарь", Item_struct[WOOD].name);
							res_count++;
							ptr_Player->stat.res_count++;
						}
						else PrintLog(log_area, "Вы разрубили дерево, но в инвентаре нет места!");
						map.map_array[next_y][next_x] = map.biome.cell_empty;
						map.entity_array_pos[next_y][next_x] = -1;
					}
					next_x = ptr_Player->coordX;
					next_y = ptr_Player->coordY;
				}
			}
			
			if ((encounter = IsPleyerOnEnemy(ptr_Player, enemy_array, enemy_count)) != -1) {
				W_EraseRefresh(map_area);
				W_EraseRefresh(info_area);
				W_EraseRefresh(log_area);
				int enctotal = EnemyEncounter(ptr_Player, &enemy_array[encounter]);
				if (enctotal == 1) { RemoveEnemy(&enemy_array, &enemy_count, encounter); ptr_Player->stat.defeated_enemies++;; }
				PrintMap(map, 50, map_area);
				PrintBottomBar(map, *ptr_Player, info_area, isMapSavedForLoop);
				printEntities(entity_array, entity_count, map_area);
				printDynamicEntities(enemy_array, enemy_count, map_area);
				mvwprintw(map_area, ptr_Player->coordY, ptr_Player->coordX, "%c", CELL_player);
				update_areas(map_area, info_area);

			}

			if (map.loop_count > MAP_LOOP_CONST && !map.isMapWithPortal) {
				int randX, randY;
				GetRandomCoords(&randX, &randY, map);
				map.map_array[randY][randX] = CELL_portal;
				mvwaddch(map_area, randY, randX, CELL_portal);
				PrintLog(log_area, "Где то появился портал...");
				PrintBottomBar(map, *ptr_Player, info_area, isMapSavedForLoop);
				update_areas(map_area, info_area);
				map.isMapWithPortal = 1;
			}
			if (map.map_array[next_y][next_x] == CELL_portal) {
				loop_end_time = time(NULL);
				if (ptr_Player->stat.has_record) {
					if (loop_end_time - loop_start_time < ptr_Player->stat.time_record) ptr_Player->stat.time_record = loop_end_time - loop_start_time;
				}
				else { ptr_Player->stat.time_record = loop_end_time - loop_start_time; ptr_Player->stat.has_record = 1; }
				map.home_range++;
				isMapSavedForLoop = 0;
				ptr_Player->stamina -= PORTAL_STAMINA_COST;
				ptr_Player->current_hour += 1;
				ptr_Player->gold += GOLD_RATE * map.home_range * map.biome.gold_rate;
				W_EraseRefresh(map_area);
				W_EraseRefresh(info_area);
				W_EraseRefresh(log_area);
				free(entity_array);
				free(enemy_array);
				DeleteMap(&map);
				wprintw(stdscr, "Создание новой карты"); wrefresh(stdscr);
				for (int i = 0; i < 4; i++) {
					Sleep(300);
					wprintw(stdscr, "."); wrefresh(stdscr);
				}
				W_EraseRefresh(stdscr);
				delwin(map_area);
				delwin(info_area);
				delwin(log_area);
				GenerateMap(&map);
				map.loop_count = 0;
				map.isMapWithPortal = 0;
				entity_array = generateStaticEntitiesArray(&map, &entity_count);
				enemy_array = generateDynamicEntitiesArray(map, &enemy_count);
				GetRandomCoords(&next_x, &next_y, map);
				ptr_Player->coordX = next_x;
				ptr_Player->coordY = next_y;
				info_area = newwin(INFO_AREA_Y_SIZE, INFO_AREA_X_SIZE, 0, map.size + 3);
				map_area = newwin(map.size, map.size, 0, 0);
				log_area = newwin(5, INFO_AREA_X_SIZE, INFO_AREA_Y_SIZE + 1, map.size + 3);
				PrintMap(map, 50, map_area);
				printEntities(entity_array, entity_count, map_area);
				printDynamicEntities(enemy_array, enemy_count, map_area);
				PrintBottomBar(map, *ptr_Player, info_area, isMapSavedForLoop);
				mvwprintw(map_area, ptr_Player->coordY, ptr_Player->coordX, "%c", CELL_player);
				update_areas(map_area, info_area);
				loop_start_time = time(NULL);
				continue;
			}
			if (key == LOW_M) {
				PrintBottomBar(map, *ptr_Player, info_area, isMapSavedForLoop);
				if (isMapSavedForLoop) PrintLog(log_area, "Вы уже записали карту для данной местности\n");
				else {
					if (AddToInventory(Item_struct[MAP].id, ptr_Player, Item_struct) != -1) isMapSavedForLoop = 1;
					else {
						PrintLog(log_area, "Нет места в инвентаре для карты!");
					}
				}
				PrintBottomBar(map, *ptr_Player, info_area, isMapSavedForLoop);
				wrefresh(info_area);
				continue;
			}
			if (next_x != ptr_Player->coordX || next_y != ptr_Player->coordY) {
				mvwprintw(map_area, ptr_Player->coordY, ptr_Player->coordX, "%c", map.map_array[ptr_Player->coordY][ptr_Player->coordX]);
				ptr_Player->coordX = next_x;
				ptr_Player->coordY = next_y;
				ptr_Player->stat.steps++;
				mvwprintw(map_area, ptr_Player->coordY, ptr_Player->coordX, "%c", CELL_player);
				ptr_Player->stamina -= 1 * map.biome.stamina_rate;
				PrintBottomBar(map, *ptr_Player, info_area, isMapSavedForLoop);
				update_areas(map_area, info_area);
			}
		}
		current_time = GetTickCount64();
	}
	journey_end = time(NULL);
	ptr_Player->stat.time_sum += journey_end - journey_start;
	if (map.home_range > ptr_Player->stat.max_range) ptr_Player->stat.max_range = map.home_range;
	JourneyResume(ptr_Player, &map);
	EraseRefresh();
	delwin(map_area);
	delwin(info_area);
	delwin(log_area);
	nodelay(stdscr, FALSE);
	free(entity_array);
	DeleteMap(&map);
	printw("Прикючение закончено!\n");

}
