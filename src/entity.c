#include "entity.h"
#include <stdio.h>


////////////////////////////////
//
//  Функции работы с сущностями 
//

void entityCreate(ENTITY** entity, int size) {

	(*entity) = (ENTITY*)malloc(size * sizeof(ENTITY));

}

void entityFree(ENTITY** entity) {
	if ((*entity) == NULL) {
		return;
	}

	free((*entity));
	(*entity) = NULL;
	printf("Память массива сущностей по адресу %p освобождена\n\n", (*entity));
}


void entityInit(ENTITY** entity, MAP* map, int size) {
	int percent, volBlock, pos, pos0, pos1, i, j, f, c;
	volBlock = (int)(map->height * map->width / size);

	f = rand() % size;
	do {
		c = rand() % size;
	} while (f == c);

	for (int k = 0; k < size; k++) {
		pos0 = k * volBlock;
		pos1 = rand() % volBlock;
		do {
			pos1++;
			pos = pos0 + pos1 % volBlock;
			i = (int)(pos / map->width);
			j = (pos % map->width);
		} while (map->ptr[i][j] != '.');

		if (k == c) { // Кристал крови 
			(*entity)[k].type = CRYSTAL; 
			(*entity)[k].symbol = '*'; 
			(*entity)[k].j = j;
			(*entity)[k].i = i;
			(*entity)[k].hp = CFM_HP;
			(*entity)[k].max_hp = CFM_HP; 
			(*entity)[k].attack = 0; 
			(*entity)[k].drop_item_id = 0;
			(*entity)[k].is_alive = 1; 
		}
		else {
			if (k == f) { // Фонтан чего-то там
				(*entity)[k].type = FOUNTAIN; 
				(*entity)[k].symbol = 'F'; 
				(*entity)[k].j = j;
				(*entity)[k].i = i;
				(*entity)[k].hp = CFM_HP;
				(*entity)[k].max_hp = CFM_HP;
				(*entity)[k].attack = 0; 
				(*entity)[k].drop_item_id = 0; 
				(*entity)[k].is_alive = 1; 
			}
			else { 
				percent = rand() % 4;
				if (percent == 0) { // Камень
					(*entity)[k].type = RESOURCE; 
					(*entity)[k].symbol = 'R'; 
					(*entity)[k].j = j;
					(*entity)[k].i = i; 
					(*entity)[k].hp = TR_HP * (1 + map->cnt * BASE_COEF);
					(*entity)[k].max_hp = TR_HP * (1 + map->cnt * BASE_COEF);
					(*entity)[k].attack = 0; 
					(*entity)[k].drop_item_id = 2; 
					(*entity)[k].is_alive = 1; 
				}
				else if (percent == 1) { // Дерево
					(*entity)[k].type = RESOURCE; 
					(*entity)[k].symbol = 'T';
					(*entity)[k].j = j;
					(*entity)[k].i = i;
					(*entity)[k].hp = TR_HP * (1 + map->cnt * BASE_COEF);
					(*entity)[k].max_hp = TR_HP * (1 + map->cnt * BASE_COEF);
					(*entity)[k].attack = 0;
					(*entity)[k].drop_item_id = 1; 
					(*entity)[k].is_alive = 1; 
				}
				else if (percent == 2) { // Монстр
					(*entity)[k].type = MONSTER; 
					(*entity)[k].symbol = 'M'; 
					(*entity)[k].j = j;
					(*entity)[k].i = i; 
					(*entity)[k].hp = MON_HP * (1 + map->cnt * BASE_COEF);
					(*entity)[k].max_hp = MON_HP * (1 + map->cnt * BASE_COEF);
					(*entity)[k].attack = MON_ATK * (1 + map->cnt * BASE_COEF);
					(*entity)[k].drop_item_id = 0; 
					(*entity)[k].is_alive = 1; 
				}
				else if (percent == 3) { // Аптека 
					(*entity)[k].type = MEDKIT; 
					(*entity)[k].symbol = '+'; 
					(*entity)[k].j = j;
					(*entity)[k].i = i;
					(*entity)[k].hp = CFM_HP;
					(*entity)[k].max_hp = CFM_HP; 
					(*entity)[k].attack = 0; 
					(*entity)[k].drop_item_id = 0; 
					(*entity)[k].is_alive = 1; 
				}
			}
		}
		map->ptr[i][j] = (*entity)[k].symbol;
	}
}

void entityСontact(ENTITY** entity) {

}