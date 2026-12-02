#ifndef UTILS_H
#define UTILS_H
#include <stdio.h>
#include <string.h>

//#include "player.h"
#include "calend.h"

#define MAX_INVENTORY 10
#define MAX_LENGHT_NAME_FARMER 65
#define MAX_LENGHT_NAME 30
#define MAX_ITEMS 10
#define MAX_LENGHT_MENU_ITEM 150

#define FILE_ITEMS "items_eng.txt"
#define FILE_DIARY "diary.txt"

#define FILE_INPUT "input.txt"
#define FILE_OUTPUT "output.txt"

#define MAX_TEXT 1024

//#include "player.h"

typedef struct {
	char farmer_name[MAX_LENGHT_NAME_FARMER];
	int curHP, maxHP; // текущее и полное здоровье
	int curStam, maxStam; // текущее и полное стамина
	int gold, row, col;
	int attack, defense;
	int boostAtk, boostDef;
	int inventory[MAX_INVENTORY];
	CALEND calend;
} PLAYER;

typedef enum {
	TOFILE,
	TOSCREEN
} PATHOUTTYPE;


typedef enum {
	RESOURCE,
	MONSTER,
	MEDKIT,
	FOUNTAIN,
	CRYSTAL
} ENTITYTYPE;

typedef struct {

	ENTITYTYPE type; // РЕСУРС, МОНСТР, АПТЕЧКА
	char symbol; // 'T', 'R', 'M', '+'
	int j, i; // Координаты на карте
	int hp, max_hp; // Прочность ресурса или здоровье зверя
	int attack; // Урон (0 для мирных ресурсов)
	int drop_item_id; // Какой ID предмета из items.txt упадёт в рюкзак
	int is_alive; // 1 -- объект на карте, 0 -- уничтожен/собран

} STRU_ENTITY;

typedef struct {

	int size;
	STRU_ENTITY* ptr;

} ENTITY;

typedef struct {

	int cntMon;
	int cntRock;
	int cntTree;

} HUNT_STATS;

////////////////////////////////
//
//  Ввод чисел и строк от пользователя
//

int  getNumber();
int  getString(char* question, char* str);
int  getKey(int* ch1);



////////////////////////////////
//
//  Ввод Ид слота и Ид предмета от пользователя
//

int  getSlot(char* question);
int  getItem(char* question, char items[][MAX_LENGHT_NAME]);


////////////////////////////////
//
//  Функции работы с Предметами 
//

/*
 * Печатает список предметов
 * @param items массив предметов
 * @return
 */
void printItems(char items[][MAX_LENGHT_NAME], FILE* file);
int  findIdByName(char item_name[MAX_LENGHT_NAME], char items[][MAX_LENGHT_NAME]);
void initItems(char items[][MAX_LENGHT_NAME]);


////////////////////////////////
//
//  Записать состояние в дневник
//

void saveDiary(PLAYER** player, char items[MAX_ITEMS][MAX_LENGHT_NAME], PATHOUTTYPE pathOut);


////////////////////////////////
//
//  Анализ логов
//

void analyseLogFile();


////////////////////////////////
//
//  Виды меню
//

int menuChoice(char menus[][MAX_LENGHT_MENU_ITEM], int n);

void calendDo(PLAYER** player);
void inventoryDo(PLAYER** player, char items[][MAX_LENGHT_NAME]);

#endif // !UTILS_H
