#ifndef ENTITY_H
#define ENTITY_H

#include <stdio.h>
#include <stdlib.h>

#include "map.h"
#include "utils.h"

#define CFM_HP 1
//#define MAX_PERCENT_R 10
//#define MAX_PERCENT_T 20
//#define MAX_PERCENT_MON 30
//#define MAX_PERCENT_MED 35
#define ENTITY_BASE_COEF 0.2
#define MON_ATK 2
#define MON_HP 10
#define TR_HP 15
#define CRISTAL_COEF 1.1
#define MON_GOLD 10



//typedef enum {
//	RESOURCE, 
//	MONSTER, 
//	MEDKIT,
//	FOUNTAIN,
//	CRYSTAL
//} ENTITYTYPE;
//
//typedef struct {
//
//	ENTITYTYPE type; // РЕСУРС, МОНСТР, АПТЕЧКА
//	char symbol; // 'T', 'R', 'M', '+'
//	int j, i; // Координаты на карте
//	int hp, max_hp; // Прочность ресурса или здоровье зверя
//	int attack; // Урон (0 для мирных ресурсов)
//	int drop_item_id; // Какой ID предмета из items.txt упадёт в рюкзак
//	int is_alive; // 1 -- объект на карте, 0 -- уничтожен/собран
//
//} ENTITY;



////////////////////////////////
//
//  Функции работы с сущностями 
//

void entityCreate(ENTITY* entity, int size);
void entityFree(ENTITY* entity);
void entityInit(ENTITY* entity, MAP* map);
int entityContact(ENTITY* entity, MAP* map, PLAYER** player, int i, int j, char items[MAX_ITEMS][MAX_LENGHT_NAME], char text[MAX_TEXT], HUNT_STATS* stats);

#endif // !ENTITY_H