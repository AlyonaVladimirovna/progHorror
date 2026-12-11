#include "utils.h"
#include "menu.h"
#include <stdio.h>
#include <direct.h>
#include <windows.h>

//я гребанный ~~архитектор~~ программист
void EraseRefresh() {
	erase();
	refresh();
}

//я гребанный ~~архитектор~~ программист мать твою 2
void W_EraseRefresh(WINDOW* window) {
	werase(window);
	wrefresh(window);
}

void PrintLog(WINDOW* log_area, const char* log, ...) {
	W_EraseRefresh(log_area);

	va_list args;
	va_start(args, log);
	vw_printw(log_area, log, args);
	va_end(args);

	wrefresh(log_area);
}

void GenerateDiary(char* character_name, int current_day, int current_hour, const ItemStack* inventory_array, const ItemsDict Item_struct[]) {
	FILE* diary = fopen("files/diary.txt", "a");
	if (diary == NULL) { printw("Не удалось открыть файл дневника\n");MenuReturn(); return; }
	fprintf(diary, "Имя: %s\nВремя: День %d, %d:00\nИнвентарь: ", character_name, current_day, current_hour);
	printw("Имя: %s\nВремя: День %d, %d:00\nИнвентарь: ", character_name, current_day, current_hour);
	for (int i = 0; i < MAX_ITEMS; i++) {
		fprintf(diary, "[%s]", INVENTORY_nameMatch(inventory_array[i].id, Item_struct));
		printw("[%s]", INVENTORY_nameMatch(inventory_array[i].id, Item_struct));
	}
	printw("\n"); refresh();
	fprintf(diary, "\n___\n");
	fclose(diary);
}



//Вычисление нового дня и часа после работы
void calculating_workHours(int work_hours, int* current_hour, int* current_day) {
	if (work_hours + *current_hour >= 24) {
		*current_hour = (*current_hour + work_hours) % 24;
		*current_day = *current_day + 1;
	}
	else *current_hour = (*current_hour + work_hours);
}


void CheckLogs() {
	FILE* logs = fopen("files/input.txt", "r");
	if (logs == NULL) {
		printw("Не удалось открыть файл с логами.\n"); MenuReturn(); return;
	}
	else {
		char file_line[256];
		char mark[32];
		int line_number = 0;
		char log_text[192];
		FILE* output = fopen("files/output.txt", "w");
		if (output == NULL) { printw("Не удалось создать output.txt\n"); { if (logs != NULL) fclose(logs); MenuReturn(); return; } }
		while (fgets(file_line, sizeof(file_line), logs) != NULL) {
			sscanf_s(file_line, "%d [%31[^]]] %191[^\r\n]", &line_number, mark, (unsigned)sizeof(mark), log_text, (unsigned)sizeof(log_text));
			if (!strcmp(mark, "WARN") || !strcmp(mark, "ERROR")) {
				fprintf(output, "%d %s\n", line_number, log_text);
				printw("%d %s\n", line_number, log_text);
			}
		}
		refresh();
		if (output != NULL) fclose(output);
	}
	if (logs != NULL) fclose(logs);

}

void TimeSkip(PlayerInstance* ptr_Player) {
	if (ptr_Player == NULL) { printw("Указатель на PlayerInstance равен NULL\n"); return; }
	int hours;
	while (1) {
		printw("Текущее время: День %d, %d:00 \nВведите сколько ждать: ", ptr_Player->current_day, ptr_Player->current_hour);
		refresh();
		hours = IntInputCheck(0, 24, "Неверный ввод, введите часы от 0 до 24, вы можете прождать только до 2:00\n");
		if ((0 <= ptr_Player->current_hour && ptr_Player->current_hour < 2 && ptr_Player->current_hour + hours < 2) || \
			(7 < ptr_Player->current_hour && ptr_Player->current_hour < 24 && ptr_Player->current_hour + hours < 26)) {
			if (ptr_Player->current_hour + hours > 23) {
				ptr_Player->current_day += 1;
				ptr_Player->current_hour = (ptr_Player->current_hour + hours) % 24;
				break;
			}
			else { ptr_Player->current_hour = ptr_Player->current_hour + hours; break; }
		}
		if (YesNoInput()) continue;
		else return;
	}
	printw("Подождал %d Часов. Текущее время: День %d, %d:00\n", hours, ptr_Player->current_day, ptr_Player->current_hour);
	refresh();
}

int PlayerSave(PlayerInstance* Player) {
	char filename[64];
	snprintf(filename, sizeof(filename), "saves/%s.bin", Player->name);

	DWORD attribute = GetFileAttributesA("saves");
	if (!(attribute != INVALID_FILE_ATTRIBUTES &&
		(attribute & FILE_ATTRIBUTE_DIRECTORY)))
		_mkdir("saves");

	FILE* savefile = fopen(filename, "wb");
	if (savefile == NULL) return 0;
	size_t saved = fwrite(Player, sizeof(PlayerInstance), 1, savefile);
	fclose(savefile);
	return saved == 1;
}

PlayerInstance* LoadSave() {
	WIN32_FIND_DATAA fd;
	HANDLE hFind = FindFirstFileA("saves\\*", &fd);
	if (hFind == INVALID_HANDLE_VALUE) return;

	char** savenames = malloc(sizeof(char*));
	savenames[0] = "Назад";
	int len = 1;
	do {
		if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
			savenames = realloc(savenames, (len + 1) * sizeof(char*));

			savenames[len] = malloc(strlen(fd.cFileName) + 1);

			strcpy_s(savenames[len], strlen(fd.cFileName) + 1, fd.cFileName);

			len++;
		}
	} while (FindNextFileA(hFind, &fd));
	FindClose(hFind);

	
	int last_menuCase = 0;
	if (len <= 1) {
		mvprintw(2, 0, "\nНет файлов загрузки!\n");
		move(0, 0); refresh();
	}
	last_menuCase = MenuSelect(stdscr, savenames, NULL, last_menuCase, len, 30);

	if (last_menuCase == 0) { 
		for (int i = 1; i < len; i++)
			free(savenames[i]);
		free(savenames);
		EraseRefresh();
		return NULL; // в main перехватываем нуль чтобы не затереть существующего персонажа
	}
	PlayerInstance* Player = malloc(sizeof(PlayerInstance));

	char save_path[64];
	snprintf(save_path, sizeof(save_path), "saves/%s", savenames[last_menuCase]);
	for (int i = 1; i < len; i++)
		free(savenames[i]);
	free(savenames);
	FILE* save = fopen(save_path, "rb");
	if (save == NULL) { EraseRefresh(); printw("Не удалось загрузить файл сохранения\n"); refresh();  free(Player); return NULL; }
	else {
		size_t readed = fread(Player, sizeof(PlayerInstance), 1, save);
		fclose(save);
		if (readed != 1) { EraseRefresh(); printw("Не удалось загрузить данные сохранения\n"); refresh(); free(Player);  return NULL; }
	}
	EraseRefresh(); printw("Персонаж загружен!\n"); refresh();
	return Player;

}