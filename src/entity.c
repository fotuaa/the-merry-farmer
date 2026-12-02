#define _CRT_SECURE_NO_WARNINGS

#include "entity.h"
#include <stdio.h>


////////////////////////////////
//
//  Функции работы с сущностями 
//

void entityCreate(ENTITY* entity, int size) {

	entity->size = size;
	entity->ptr = (STRU_ENTITY*)malloc(entity->size * sizeof(STRU_ENTITY));

}

void entityFree(ENTITY* entity) {
	if (entity->ptr == NULL) {
		return;
	}

	printf("Память массива сущностей по адресу %p освобождена\n\n", entity->ptr);
	free(entity->ptr);
	entity->ptr = NULL;

}


void entityInit(ENTITY* entity, MAP* map) {
	int percent, volBlock, pos, pos0, pos1, i, j, f, c;
	volBlock = (int)(map->height * map->width / entity->size);

	f = rand() % entity->size;
	do {
		c = rand() % entity->size;
	} while (f == c);

	for (int k = 0; k < entity->size; k++) {
		pos0 = k * volBlock;
		pos1 = rand() % volBlock;
		do {
			pos1++;
			pos = pos0 + pos1 % volBlock;
			i = (int)(pos / map->width);
			j = (pos % map->width);
		} while (map->ptr[i][j] != '.');

		if (k == c) { // Кристал крови 
			entity->ptr[k].type = CRYSTAL;
			entity->ptr[k].symbol = '*';
			entity->ptr[k].j = j;
			entity->ptr[k].i = i;
			entity->ptr[k].hp = CFM_HP;
			entity->ptr[k].max_hp = CFM_HP;
			entity->ptr[k].attack = 0;
			entity->ptr[k].drop_item_id = 0;
			entity->ptr[k].is_alive = 1;
		}
		else {
			if (k == f) { // Фонтан чего-то там
				entity->ptr[k].type = FOUNTAIN;
				entity->ptr[k].symbol = 'F';
				entity->ptr[k].j = j;
				entity->ptr[k].i = i;
				entity->ptr[k].hp = CFM_HP;
				entity->ptr[k].max_hp = CFM_HP;
				entity->ptr[k].attack = 0;
				entity->ptr[k].drop_item_id = 0;
				entity->ptr[k].is_alive = 1;
			}
			else { 
				percent = rand() % 4;
				if (percent == 0) { // Камень
					entity->ptr[k].type = RESOURCE;
					entity->ptr[k].symbol = 'R';
					entity->ptr[k].j = j;
					entity->ptr[k].i = i;
					entity->ptr[k].hp = (int)(TR_HP * (1 + map->cnt * ENTITY_BASE_COEF));
					entity->ptr[k].max_hp = (int)(TR_HP * (1 + map->cnt * ENTITY_BASE_COEF));
					entity->ptr[k].attack = 0;
					entity->ptr[k].drop_item_id = 2;
					entity->ptr[k].is_alive = 1;
				}
				else if (percent == 1) { // Дерево
					entity->ptr[k].type = RESOURCE;
					entity->ptr[k].symbol = 'T';
					entity->ptr[k].j = j;
					entity->ptr[k].i = i;
					entity->ptr[k].hp = (int)(TR_HP * (1 + map->cnt * ENTITY_BASE_COEF));
					entity->ptr[k].max_hp = (int)(TR_HP * (1 + map->cnt * ENTITY_BASE_COEF));
					entity->ptr[k].attack = 0;
					entity->ptr[k].drop_item_id = 1;
					entity->ptr[k].is_alive = 1;
				}
				else if (percent == 2) { // Монстр
					entity->ptr[k].type = MONSTER;
					entity->ptr[k].symbol = 'M';
					entity->ptr[k].j = j;
					entity->ptr[k].i = i; 
					entity->ptr[k].hp = (int)(MON_HP * (1 + map->cnt * ENTITY_BASE_COEF));
					entity->ptr[k].max_hp = (int)(MON_HP * (1 + map->cnt * ENTITY_BASE_COEF));
					entity->ptr[k].attack = (int)(MON_ATK * (1 + map->cnt * ENTITY_BASE_COEF));
					entity->ptr[k].drop_item_id = (rand() % MAX_ITEMS);
					entity->ptr[k].is_alive = 1; 
				}
				else if (percent == 3) { // Аптека 
					entity->ptr[k].type = MEDKIT; 
					entity->ptr[k].symbol = '+'; 
					entity->ptr[k].j = j;
					entity->ptr[k].i = i;
					entity->ptr[k].hp = CFM_HP;
					entity->ptr[k].max_hp = CFM_HP; 
					entity->ptr[k].attack = 0; 
					entity->ptr[k].drop_item_id = 0; 
					entity->ptr[k].is_alive = 1; 
				}
			}
		}
		map->ptr[i][j] = entity->ptr[k].symbol;
	}
}

int entityContact(ENTITY* entity, MAP* map, PLAYER** player, int i, int j, char items[MAX_ITEMS][MAX_LENGHT_NAME], char text[MAX_TEXT], HUNT_STATS* huntStats) {
	
	int num = -1, move = 0, idSlot = 0, damage, fullAttack = 0;
	char strNum[MAX_TEXT] = {0};

	(*player)->curStam -= 2;
	if ((*player)->curStam <= 0)
		return move;
	
	fullAttack = ((*player)->attack + (*player)->boostAtk);

	for (int k = 0; k < entity->size; k++) {
		if (entity->ptr[k].j == j && entity->ptr[k].i == i) {
			num = k;
			break;
		}
	}

	switch (entity->ptr[num].symbol) {

		case 'R': // Камень
		case 'T': // Дерево

			strcat(text, "Вы ударили ресурс. Его здоровье: \0");
			sprintf(strNum, "%d", entity->ptr[num].hp);
			strcat(text, strNum);
			strcat(text, ", Ваш урон: \0");
			sprintf(strNum, "%d", fullAttack);
			strcat(text, strNum);
			strcat(text, ". \0");

			entity->ptr[num].hp -= fullAttack;

			if (entity->ptr[num].hp <= 0) {
				move = 1;
				entity->ptr[num].is_alive = 0;
				map->ptr[i][j] = '.';

				if (entity->ptr[num].symbol == 'T')
					huntStats->cntTree++;
				else
					huntStats->cntRock++;

				idSlot = playerFindEmptySlot(&(*player));
				if (idSlot != -1) {
					(*player)->inventory[idSlot] = entity->ptr[num].drop_item_id;
					strcat(text, "Он разрушен, получен: \0");
					strcat(text, items[entity->ptr[num].drop_item_id]);
				}
				else
					strcat(text, "Рюкзак полон!\0");
			}

			break;

		case 'M': // Монстр

			strcat(text, "Вы ударили монстра. Его здоровье: \0");
			sprintf(strNum, "%d", entity->ptr[num].hp);
			strcat(text, strNum);
			strcat(text, ", Ваш урон: \0");
			sprintf(strNum, "%d", fullAttack);
			strcat(text, strNum);
			strcat(text, ". \0");

			entity->ptr[num].hp -= fullAttack;

			if (entity->ptr[num].hp <= 0) {
				move = 1;
				entity->ptr[num].is_alive = 0;
				map->ptr[i][j] = '.';
				huntStats->cntMon++;

				(*player)->gold += (int)(MON_GOLD * (1 + map->cnt));
				if (entity->ptr[num].drop_item_id != 0) {
					idSlot = playerFindEmptySlot(&(*player));
					if (idSlot != -1) {
						(*player)->inventory[idSlot] = entity->ptr[num].drop_item_id;
						strcat(text, "Монстр повержен, Вы получили: \0");
						strcat(text, items[entity->ptr[num].drop_item_id]);
					}
					else
						strcat(text, "Монстр повержен, но рюкзак полон!\0");
				}
				else {
					strcat(text, "Монстр повержен, кажется его карманы пусты...\0");
				}
			}
			else {
				fullAttack = entity->ptr[num].attack - ((*player)->defense / 2);
				if (fullAttack < 1)
					fullAttack = 1;
				
				strcat(text, "Вы получили удар от монстра. Ваше здоровье: \0");
				sprintf(strNum, "%d", (*player)->curHP);
				strcat(text, strNum);
				strcat(text, ", его урон: \0");
				sprintf(strNum, "%d", fullAttack);
				strcat(text, strNum);
				strcat(text, ". \0");

				(*player)->curHP -= fullAttack;
			}

			break;

		case '+': // Аптека
			
			strcat(text, "Вы подобрали аптечку: восстановили здоровье и выносливость. \0");
			move = 1;
			entity->ptr[num].is_alive = 0;
			map->ptr[i][j] = '.';

			(*player)->curHP = (*player)->maxHP;
			(*player)->curStam = (*player)->maxStam;

			break;

		case 'F': // Фонтан чего-то там

			strcat(text, "Вы сломали фонтан (он грустит Т.Т). \0");
			move = 1;
			entity->ptr[num].is_alive = 0;
			map->ptr[i][j] = '.';

			if ((rand() % 2) == 0) {
				(*player)->boostAtk = 1 - (rand() % 2) * 2;
				strcat(text, "Получен бонус атаки: \0");
				strcat(text, ((*player)->boostAtk < 0) ? "-1\0" : "+1\0");
			}
			else {
				(*player)->boostDef = 1 - (rand() % 2) * 2;
				strcat(text, "Получен бонус защиты: \0");
				strcat(text, ((*player)->boostDef < 0) ? "-1\0" : "+1\0");
			}
			break;

		case '*': // Кристалл

			strcat(text, "Вы разбили кристалл: максимальное хп увеличено, нынешее здоровье ополовинено. \0");
			move = 1;
			entity->ptr[num].is_alive = 0;
			map->ptr[i][j] = '.';

			(*player)->curHP = (int)(*player)->curHP / 2;
			(*player)->maxHP = (int)(*player)->maxHP * CRISTAL_COEF;

			break;

		default:
			strcat(text, "Ошибка: неопознаный лесной объект\0");
			break;
	}

	return move;

}

