#define _CRT_SECURE_NO_WARNINGS

#include <stdlib.h>
#include <math.h>

#include "map.h"

////////////////////////////////
//
//  Работа с погодой на карте
//

void weatherInit(MAP* map) {
	map->weath.temperature = 20 - (rand() % TEMP_RANGE);
	map->weath.windPower = (rand() % TEMP_RANGE);
	map->weath.wt = (WEATHERTYPE)(rand() % 4);
}

char* weatherName(MAP* map) {
	switch (map->weath.wt) {
	case SUNNY:    return "SUNNY (все хорошо)\0";
	case RAINFALL: return "RAINFALL (x2 выносливости на шаг)\0";
	case FOG:      return "FOG (очертания предметов)\0";
	case STORM:    return "STORM (может сдуть при ходе)\0";
	default:       return "\0";
	}
}


////////////////////////////////
//
//  Работа с картой
//


void mapCreate(MAP* map, int height, int width) {

	map->height = height;
	map->width = width;
	map->ptr = (char**)malloc(height * sizeof(char*));
	for (int i = 0; i < height; i++) {
		map->ptr[i] = (char*)malloc(width * sizeof(char));
	}

	//map->row = 0;
	//map->col = 0;
	map->cnt = 0;
	map->radius = 5;
	map->stepLight = 0;
	map->row_Light = 0;
	map->col_Light = 0;

	weatherInit(map);
}

void mapFree(MAP* map) {

	for (int i = 0; i < map->height; i++) {
		free(map->ptr[i]);
		map->ptr[i] = NULL;
	}
	free(map->ptr);
	map->ptr = NULL;

	map->height = 0;
	map->width = 0;
}

void mapInit(MAP* map, PLAYER** player, ENTITY* entity) {

	int i, j;
	char ch;
	for (i = 0; i < map->height; i++) {
		for (j = 0; j < map->width; j++) {
			if (i == (*player)->row && j == (*player)->col) {
				ch = '@';
			}
			else {
				ch = '.';
			}

			map->ptr[i][j] = ch;
		}
	}

	i = rand() % map->height;
	j = (rand() % (map->width - 1) + 1 + (*player)->col) % map->width;
	map->ptr[i][j] = '^';


	entityInit(entity, map);

	map->ptr[(*player)->row][(*player)->col] = '.';

	(*player)->boostAtk = 0;
	(*player)->boostDef = 0;

}

int mapIsFire(MAP* map, PLAYER** player) {
	return (map->ptr[(*player)->row][(*player)->col] == '^') ? 1 : 0;
}

void mapLightOn(MAP* map, PLAYER** player) {
	map->stepLight = 3;
	map->row_Light = (*player)->row;
	map->col_Light = (*player)->col;
}

void mapPrint(MAP* map, PLAYER** player, ENTITY* entity) {

	int r = 0;

	printf("\033[2J");   // Очистить экран
	printf("\033[0;0H"); // Позиционируемся в верхний левый угол экрана
	printf("Адрес карты: \x1b[44m %p \x1b[0m | Сущностей: \x1b[44m %p \x1b[0m \n", map->ptr, entity->ptr);
	printf("Движение: \x1b[44m W,A,S,D \x1b[0m | Крик: \x1b[44m L \x1b[0m | Инвентарь: \x1b[44m B \x1b[0m  |  Выход: \x1b[44m Q \x1b[0m\n");
	for (int i = 0; i < map->height; i++) {
		for (int j = 0; j < map->width; j++) {
			printf("+---");
		}
		printf("+\n");
		for (int j = 0; j < map->width; j++) {
			if (i == (*player)->row && j == (*player)->col) {
				printf("| \x1B[32m@\x1B[0m ");
			}
			else {
				if (map->stepLight == 0) {
					printf("| \x1B[36m?\x1B[0m ");
				}
				else {
					r = (int)sqrt((map->row_Light - i) * (map->row_Light - i) + (map->col_Light - j) * (map->col_Light - j));
					if (r > map->radius) {
						printf("| \x1B[36m?\x1B[0m ");
					}
					else {
						if (map->ptr[i][j] == '^') {
							printf("| \x1B[31m^\x1B[0m ");
						}
						else {
							printf("| %c ", (((map->weath.wt == FOG) && (map->ptr[i][j] != '.')) ? 'O' : map->ptr[i][j]));
						}
					}
				}
			}
		}
		printf("|\n");
	}
	for (int j = 0; j < map->width; j++) {
		printf("+---");
	}
	printf("+\n");
	printf("Здоровье: \x1b[44m %d / %d \x1b[0m | Выносливость: \x1b[44m %d / %d \x1b[0m | Золото: \x1b[44m %d \x1b[0m \n", 
		(*player)->curHP, (*player)->maxHP, (*player)->curStam, (*player)->maxStam, (*player)->gold);
	printf("Этаж: \x1b[44m %d \x1b[0m | Время: \x1b[44m %d:00 \x1b[0m | Погода: \x1b[44m %s \x1b[0m\n\n",
		map->cnt, (*player)->calend.current_hour, weatherName(map));
	
}

void mapMove(MAP* map, PLAYER** player, ENTITY* entity, DIRECTIONS arrow, char items[MAX_ITEMS][MAX_LENGHT_NAME], char text[MAX_TEXT], HUNT_STATS* huntStats) {
	int new = 0, step = 0, newForest = 0, priceStep = 1;
	char ch = 0;

	if ((map->weath.wt == STORM) && ((rand() % MAX_PERCENT) <= PERCENT_MOVE)) {
		arrow = (DIRECTIONS) (rand() % 4);
	}
	 
	if (arrow == UP) {
		if ((*player)->row == 0) {
			(*player)->row = map->height - 1;
			step = 1;
			newForest = 1;
		}
		else {
			new = (*player)->row - 1;
			ch = map->ptr[new][(*player)->col];
			if (ch == '.' || ch == '^' || entityContact(entity, map, &(*player), new, (*player)->col, items, text, huntStats) == 1) {
				(*player)->row = new;
				step = 1;
			}
		}
	}

	if (arrow == DOWN) {
		if ((*player)->row == map->height - 1) {
			(*player)->row = 0;
			step = 1;
			newForest = 1;
		}
		else {
			new = (*player)->row + 1;
			ch = map->ptr[new][(*player)->col];
			if (ch == '.' || ch == '^' || entityContact(entity, map, &(*player), new, (*player)->col, items, text, huntStats) == 1) {
				(*player)->row = new;
				step = 1;
			}

		}
	}

	if (arrow == RIGHT) {
		if ((*player)->col == map->width - 1) {
			(*player)->col = 0;
			step = 1;
			newForest = 1;
		}
		else {
			new = (*player)->col + 1;
			ch = map->ptr[(*player)->row][new];
			if (ch == '.' || ch == '^' || entityContact(entity, map, &(*player), (*player)->row, new, items, text, huntStats) == 1) {
				(*player)->col = new;
				step = 1;
			}
		}
	}

	if (arrow == LEFT) {
		if ((*player)->col == 0) {
			(*player)->col = map->width - 1;
			step = 1;
			newForest = 1;
		}
		else {
			new = (*player)->col - 1;
			ch = map->ptr[(*player)->row][new];
			if (ch == '.' || ch == '^' || entityContact(entity, map, &(*player), (*player)->row, new, items, text, huntStats) == 1) {
				(*player)->col = new;
				step = 1;
			}
		}
	}

	if (map->weath.wt == RAINFALL)
		priceStep = 2;

	if (newForest == 1) {
		mapInit(map, &(*player), entity);
		map->cnt++;

		priceStep = priceStep * 5;
		(*player)->curStam = ((*player)->curStam <= priceStep) ? 0 : (*player)->curStam - priceStep;
		weatherInit(map);
		
		calendMove(&(*player)->calend, 1);
		(*player)->gold += BASE_COEF * map->cnt;
		map->stepLight = 0;
	} 
	else if (step == 1) {
		(*player)->curStam = ((*player)->curStam <= priceStep) ? 0 : (*player)->curStam - priceStep;
		if (map->stepLight > 0) {
			map->stepLight--;
		}
	}
}

void mapDiary(MAP* map, PLAYER** player, HUNT_STATS* huntStats) {

	if ((*player) == NULL) {
		printf("Игрок не создан\n");
		return;
	}

	FILE* file;

	file = fopen(FILE_DIARY, "a");
	if (file == NULL) {
		printf("Ошибка: не удалось создать файл %s!\n", FILE_DIARY);
		return;
	}
	
	fprintf(file, "\t*** Новая запись в дневнике:\n");
	fprintf(file, "Поход завершeн на день %d. \nПройдено этажей %d, собрано ресурсов %d (камни: %d, поленья: %d), убито монстров %d. \n", 
					(*player)->calend.current_day, map->cnt, huntStats->cntRock + huntStats->cntTree, huntStats->cntRock, huntStats->cntTree, huntStats->cntMon);
	fprintf(file, "\n\n");


	fclose(file);
	
}

void mapPlay(PLAYER** player, char items[MAX_ITEMS][MAX_LENGHT_NAME]) {

	if ((*player) == NULL) {
		printf("Игрок не создан\n");
		return;
	}
	if (calendIsNight(&(*player)->calend) == 1) {
		printf("Уже ночь\n");
		return;
	}
	if ((&(*player)->curStam) <= 0) {
		printf("Вы устали (стамина на нуле)\n");
		return;
	}

	(*player)->row = 0;
	(*player)->col = 0;

	unsigned char ch = 0, s[2];
	char text[MAX_TEXT] = {0};
	int ch1 = 0, ch2 = 0;

	int quit = 0, size;
	MAP map;
	ENTITY entity;
	HUNT_STATS huntStats = {0};
	
	mapCreate(&map, (rand() % (MAX_RANGE)) + 5, (rand() % (MAX_RANGE)) + 5);

	size = (int)(map.height * map.width * 0.3);
	entityCreate(&entity, size);

	mapInit(&map, &(*player), &entity);

	do
	{
		mapPrint(&map, &(*player), &entity);
		printf("%s\n", text);
		text[0] = '\0';

		// для винды
		ch1 = getch();
		if (ch1 == 0 || ch1 == 224) {
			ch2 = getch();
		}
		else {
			ch2 = ch1;
			ch1 = -1;
		}
		ch = toupper((unsigned char)ch2);

		// универсальный метод
		//scanf("%1s", s);
		//ch = toupper(s[0]);

		switch (ch) {
		case 87: // 'W':
			mapMove(&map, &(*player), &entity, UP, items, text, &huntStats);
			break;

		case 65: // 'A':
			mapMove(&map, &(*player), &entity, LEFT, items, text, &huntStats);
			break;

		case 83: // 'S':
			mapMove(&map, &(*player), &entity, DOWN, items, text, &huntStats);
			break;

		case 68: // 'D':
			mapMove(&map, &(*player), &entity, RIGHT, items, text, &huntStats);
			break;

		case 81: // 'Q':
			quit = mapIsFire(&map, &(*player));
			break;

		case 76: // 'L':
			mapLightOn(&map, &(*player));
			strcpy(text, "Вы крикнули (дятлы в шоке). \0");

			break;
		case 66: // 'B':
			strcpy(text, "Список инвентаря: \0");
			for (int id_slot = 0; id_slot < MAX_INVENTORY; id_slot++) {
				strcat(text, items[(*player)->inventory[id_slot]]);
				if (id_slot < MAX_INVENTORY - 1)
					strcat(text, ", \0");
			}

			break;
		}

		if ((calendIsNight(&(*player)->calend) == 1) || ((*player)->curStam <= 0) || ((*player)->curHP <= 0)) {
			printf("Вы упали в обморок и возвращаетесь домой. Стоимость услуг спасателей составила %d ¢\n", ((*player)->gold - (int)((*player)->gold / 2)));
			(*player)->gold = (int)((*player)->gold / 2);
			printf("Здоровье: %d, выносливость: %d, золото: %d, время: %d:00\n",
				(*player)->curHP, (*player)->curStam, (*player)->gold, (*player)->calend.current_hour);
			
			break;
		}
		

	} while (quit == 0);

	mapDiary(&map, &(*player), &huntStats);
	entityFree(&entity);
	mapFree(&map);
}