#ifndef GAME_H
#define GAME_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_NAME 100
#define MAX_ITEMS 10
#define MAX_BUILDINGS 10

typedef struct Item Item;
typedef struct Inventory Inventory;
typedef struct IHeroClass IHeroClass;
typedef struct Hero Hero;
typedef struct IBuilding IBuilding;
typedef struct Village Village;
typedef struct Merchant Merchant;
typedef struct Blacksmith Blacksmith;
typedef struct Inn Inn;
typedef struct Monster Monster;
typedef struct BasicMonsterFactory BasicMonsterFactory;
typedef struct GameEngine GameEngine;

typedef enum {
    ITEM_POTION,
    ITEM_SWORD,
    ITEM_SHIELD,
    ITEM_MAGIC_WAND
} ItemType;

struct Item {
    char name[MAX_NAME];
    int price;
    ItemType type;
    int healAmount;
    int attackBonus;
    int defenseBonus;
};

struct Inventory {
    Item* items[MAX_ITEMS];
    int count;
};

struct IHeroClass {
    float (*damageMultiplier)(void);
    float (*dodgeChance)(void);
    bool (*canEquip)(Item* item);
};

struct Hero {
    char m_name[MAX_NAME];
    int m_health;
    int m_attack;
    int m_defense;
    int m_money;
    Inventory* m_inventory;
    IHeroClass* m_class;
};

struct IBuilding {
    char name[MAX_NAME];
    void (*interact)(IBuilding* self, Hero* hero);
};

struct Village {
    char m_name[MAX_NAME];
    IBuilding* buildings[MAX_BUILDINGS];
    int buildingCount;
};

struct Merchant {
    IBuilding building;
    Item* potions[MAX_ITEMS];
    int potionCount;
};

struct Blacksmith {
    IBuilding building;
    Item* weapons[MAX_ITEMS];
    int weaponCount;
};

struct Inn {
    IBuilding building;
    int healCost;
};

struct Monster {
    char name[MAX_NAME];
    int m_health;
    int m_attack;
};

struct BasicMonsterFactory {
    Monster* (*createMonster)(int level);
};

struct GameEngine {
    bool running;
};

Item* Item_create(const char* name, int price, ItemType type);
void Item_destroy(Item* item);

Inventory* Inventory_create(void);
void Inventory_destroy(Inventory* inv);
void Inventory_addItem(Inventory* inv, Item* item);
Item* Inventory_getItem(Inventory* inv, int index);

IHeroClass* WarriorClass_create(void);
IHeroClass* MagicianClass_create(void);
IHeroClass* PaladinClass_create(void);
void HeroClass_destroy(IHeroClass* hc);

Hero* Hero_create(const char* name, IHeroClass* heroClass);
void Hero_destroy(Hero* hero);
void Hero_setClass(Hero* hero, IHeroClass* heroClass);
void Hero_showStats(Hero* hero);
void Hero_buyPotion(Hero* hero, Merchant* merchant);
void Hero_drinkPotion(Hero* hero, int indexPotion);
void Hero_addToInventory(Hero* hero, Item* item);
Inventory* Hero_getInventory(Hero* hero);
bool Hero_attemptDodge(Hero* hero);
int Hero_getDamage(Hero* hero);
bool Hero_canEquip(Hero* hero, Item* item);

void Merchant_interact(IBuilding* self, Hero* hero);
Merchant* Merchant_create(const char* name);
void Merchant_destroy(Merchant* merchant);

void Blacksmith_interact(IBuilding* self, Hero* hero);
Blacksmith* Blacksmith_create(const char* name);
void Blacksmith_destroy(Blacksmith* blacksmith);

void Inn_interact(IBuilding* self, Hero* hero);
Inn* Inn_create(const char* name);
void Inn_destroy(Inn* inn);

Village* Village_create(const char* name);
void Village_destroy(Village* village);
void Village_addBuilding(Village* village, IBuilding* building);

Monster* Monster_create(const char* name, int health, int attack);
void Monster_destroy(Monster* monster);
void Monster_takeDamage(Monster* monster, int damage);
int Monster_attack(Monster* monster);

BasicMonsterFactory* BasicMonsterFactory_create(void);
void BasicMonsterFactory_destroy(BasicMonsterFactory* factory);
Monster* BasicMonsterFactory_createMonster(int level);

GameEngine* GameEngine_getInstance(void);
void GameEngine_run(GameEngine* engine);
void GameEngine_update(GameEngine* engine);
void GameEngine_stop(GameEngine* engine);

#endif
