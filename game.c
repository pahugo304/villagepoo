#include "game.h"

Item* Item_create(const char* name, int price, ItemType type) {
    Item* item = (Item*)malloc(sizeof(Item));
    strncpy(item->name, name, MAX_NAME - 1);
    item->name[MAX_NAME - 1] = '\0';
    item->price = price;
    item->type = type;
    
    switch(type) {
        case ITEM_POTION:
            item->healAmount = 50;
            item->attackBonus = 0;
            item->defenseBonus = 0;
            break;
        case ITEM_SWORD:
            item->healAmount = 0;
            item->attackBonus = 10;
            item->defenseBonus = 0;
            break;
        case ITEM_SHIELD:
            item->healAmount = 0;
            item->attackBonus = 0;
            item->defenseBonus = 10;
            break;
        case ITEM_MAGIC_WAND:
            item->healAmount = 0;
            item->attackBonus = 15;
            item->defenseBonus = 0;
            break;
    }
    
    return item;
}

void Item_destroy(Item* item) {
    free(item);
}

Inventory* Inventory_create(void) {
    Inventory* inv = (Inventory*)malloc(sizeof(Inventory));
    inv->count = 0;
    for(int i = 0; i < MAX_ITEMS; i++) {
        inv->items[i] = NULL;
    }
    return inv;
}

void Inventory_destroy(Inventory* inv) {
    for(int i = 0; i < inv->count; i++) {
        Item_destroy(inv->items[i]);
    }
    free(inv);
}

void Inventory_addItem(Inventory* inv, Item* item) {
    if(inv->count < MAX_ITEMS) {
        inv->items[inv->count++] = item;
    }
}

Item* Inventory_getItem(Inventory* inv, int index) {
    if(index >= 0 && index < inv->count) {
        return inv->items[index];
    }
    return NULL;
}

float WarriorClass_damageMultiplier(void) {
    return 1.5f;
}

float WarriorClass_dodgeChance(void) {
    return 0.1f;
}

bool WarriorClass_canEquip(Item* item) {
    return item->type == ITEM_SWORD || item->type == ITEM_SHIELD;
}

IHeroClass* WarriorClass_create(void) {
    IHeroClass* hc = (IHeroClass*)malloc(sizeof(IHeroClass));
    hc->damageMultiplier = WarriorClass_damageMultiplier;
    hc->dodgeChance = WarriorClass_dodgeChance;
    hc->canEquip = WarriorClass_canEquip;
    return hc;
}

float MagicianClass_damageMultiplier(void) {
    return 2.0f;
}

float MagicianClass_dodgeChance(void) {
    return 0.3f;
}

bool MagicianClass_canEquip(Item* item) {
    return item->type == ITEM_MAGIC_WAND;
}

IHeroClass* MagicianClass_create(void) {
    IHeroClass* hc = (IHeroClass*)malloc(sizeof(IHeroClass));
    hc->damageMultiplier = MagicianClass_damageMultiplier;
    hc->dodgeChance = MagicianClass_dodgeChance;
    hc->canEquip = MagicianClass_canEquip;
    return hc;
}

float PaladinClass_damageMultiplier(void) {
    return 1.2f;
}

float PaladinClass_dodgeChance(void) {
    return 0.15f;
}

bool PaladinClass_canEquip(Item* item) {
    return item->type == ITEM_SWORD || item->type == ITEM_SHIELD;
}

IHeroClass* PaladinClass_create(void) {
    IHeroClass* hc = (IHeroClass*)malloc(sizeof(IHeroClass));
    hc->damageMultiplier = PaladinClass_damageMultiplier;
    hc->dodgeChance = PaladinClass_dodgeChance;
    hc->canEquip = PaladinClass_canEquip;
    return hc;
}

void HeroClass_destroy(IHeroClass* hc) {
    free(hc);
}

Hero* Hero_create(const char* name, IHeroClass* heroClass) {
    Hero* hero = (Hero*)malloc(sizeof(Hero));
    strncpy(hero->m_name, name, MAX_NAME - 1);
    hero->m_name[MAX_NAME - 1] = '\0';
    hero->m_health = 100;
    hero->m_attack = 10;
    hero->m_defense = 5;
    hero->m_money = 100;
    hero->m_inventory = Inventory_create();
    hero->m_class = heroClass;
    return hero;
}

void Hero_destroy(Hero* hero) {
    Inventory_destroy(hero->m_inventory);
    free(hero);
}

void Hero_setClass(Hero* hero, IHeroClass* heroClass) {
    hero->m_class = heroClass;
}

void Hero_showStats(Hero* hero) {
    printf("\n=== Stats de %s ===\n", hero->m_name);
    printf("Sante: %d\n", hero->m_health);
    printf("Attaque: %d\n", hero->m_attack);
    printf("Defense: %d\n", hero->m_defense);
    printf("Argent: %d\n", hero->m_money);
    printf("Items dans l'inventaire: %d\n", hero->m_inventory->count);
}

void Hero_buyPotion(Hero* hero, Merchant* merchant) {
    if(merchant->potionCount > 0) {
        Item* potion = merchant->potions[0];
        if(hero->m_money >= potion->price) {
            hero->m_money -= potion->price;
            Item* newPotion = Item_create(potion->name, potion->price, potion->type);
            Hero_addToInventory(hero, newPotion);
            printf("%s a achete une potion pour %d pieces d'or\n", hero->m_name, potion->price);
        } else {
            printf("Pas assez d'argent!\n");
        }
    }
}

void Hero_drinkPotion(Hero* hero, int indexPotion) {
    Item* potion = Inventory_getItem(hero->m_inventory, indexPotion);
    if(potion && potion->type == ITEM_POTION) {
        hero->m_health += potion->healAmount;
        printf("%s boit une potion et recupere %d PV\n", hero->m_name, potion->healAmount);
    }
}

void Hero_addToInventory(Hero* hero, Item* item) {
    Inventory_addItem(hero->m_inventory, item);
}

Inventory* Hero_getInventory(Hero* hero) {
    return hero->m_inventory;
}

bool Hero_attemptDodge(Hero* hero) {
    if(hero->m_class) {
        float chance = hero->m_class->dodgeChance();
        return ((float)rand() / RAND_MAX) < chance;
    }
    return false;
}

int Hero_getDamage(Hero* hero) {
    float multiplier = hero->m_class ? hero->m_class->damageMultiplier() : 1.0f;
    return (int)(hero->m_attack * multiplier);
}

bool Hero_canEquip(Hero* hero, Item* item) {
    if(hero->m_class) {
        return hero->m_class->canEquip(item);
    }
    return false;
}

void Merchant_interact(IBuilding* self, Hero* hero) {
    Merchant* merchant = (Merchant*)self;
    printf("\n=== Bienvenue chez le Marchand ===\n");
    printf("1. Acheter une potion (20 pieces)\n");
    printf("2. Quitter\n");
    
    int choice;
    printf("Choix: ");
    if(scanf("%d", &choice) != 1) {
        choice = 2;
    }
    while(getchar() != '\n');
    
    if(choice == 1) {
        Hero_buyPotion(hero, merchant);
    }
}

Merchant* Merchant_create(const char* name) {
    Merchant* merchant = (Merchant*)malloc(sizeof(Merchant));
    strncpy(merchant->building.name, name, MAX_NAME - 1);
    merchant->building.name[MAX_NAME - 1] = '\0';
    merchant->building.interact = Merchant_interact;
    
    merchant->potionCount = 1;
    merchant->potions[0] = Item_create("Potion de soin", 20, ITEM_POTION);
    
    return merchant;
}

void Merchant_destroy(Merchant* merchant) {
    for(int i = 0; i < merchant->potionCount; i++) {
        Item_destroy(merchant->potions[i]);
    }
    free(merchant);
}

void Blacksmith_interact(IBuilding* self, Hero* hero) {
    Blacksmith* blacksmith = (Blacksmith*)self;
    printf("\n=== Bienvenue chez le Forgeron ===\n");
    printf("1. Acheter une epee (50 pieces)\n");
    printf("2. Acheter un bouclier (40 pieces)\n");
    printf("3. Quitter\n");
    
    int choice;
    printf("Choix: ");
    if(scanf("%d", &choice) != 1) {
        choice = 3;
    }
    while(getchar() != '\n');
    
    if(choice == 1 && hero->m_money >= 50) {
        hero->m_money -= 50;
        Item* sword = Item_create("Epee", 50, ITEM_SWORD);
        Hero_addToInventory(hero, sword);
        hero->m_attack += sword->attackBonus;
        printf("Epee achetee!\n");
    } else if(choice == 2 && hero->m_money >= 40) {
        hero->m_money -= 40;
        Item* shield = Item_create("Bouclier", 40, ITEM_SHIELD);
        Hero_addToInventory(hero, shield);
        hero->m_defense += shield->defenseBonus;
        printf("Bouclier achete!\n");
    }
}

Blacksmith* Blacksmith_create(const char* name) {
    Blacksmith* blacksmith = (Blacksmith*)malloc(sizeof(Blacksmith));
    strncpy(blacksmith->building.name, name, MAX_NAME - 1);
    blacksmith->building.name[MAX_NAME - 1] = '\0';
    blacksmith->building.interact = Blacksmith_interact;
    
    blacksmith->weaponCount = 2;
    blacksmith->weapons[0] = Item_create("Epee", 50, ITEM_SWORD);
    blacksmith->weapons[1] = Item_create("Bouclier", 40, ITEM_SHIELD);
    
    return blacksmith;
}

void Blacksmith_destroy(Blacksmith* blacksmith) {
    for(int i = 0; i < blacksmith->weaponCount; i++) {
        Item_destroy(blacksmith->weapons[i]);
    }
    free(blacksmith);
}

void Inn_interact(IBuilding* self, Hero* hero) {
    Inn* inn = (Inn*)self;
    printf("\n=== Bienvenue a l'Auberge ===\n");
    printf("1. Se reposer (cout: %d pieces)\n", inn->healCost);
    printf("2. Quitter\n");
    
    int choice;
    printf("Choix: ");
    if(scanf("%d", &choice) != 1) {
        choice = 2;
    }
    while(getchar() != '\n');
    
    if(choice == 1 && hero->m_money >= inn->healCost) {
        hero->m_money -= inn->healCost;
        hero->m_health = 100;
        printf("Vous vous reposez et recuperez toute votre sante!\n");
    } else if(choice == 1) {
        printf("Pas assez d'argent!\n");
    }
}

Inn* Inn_create(const char* name) {
    Inn* inn = (Inn*)malloc(sizeof(Inn));
    strncpy(inn->building.name, name, MAX_NAME - 1);
    inn->building.name[MAX_NAME - 1] = '\0';
    inn->building.interact = Inn_interact;
    inn->healCost = 30;
    return inn;
}

void Inn_destroy(Inn* inn) {
    free(inn);
}

Village* Village_create(const char* name) {
    Village* village = (Village*)malloc(sizeof(Village));
    strncpy(village->m_name, name, MAX_NAME - 1);
    village->m_name[MAX_NAME - 1] = '\0';
    village->buildingCount = 0;
    for(int i = 0; i < MAX_BUILDINGS; i++) {
        village->buildings[i] = NULL;
    }
    return village;
}

void Village_destroy(Village* village) {
    free(village);
}

void Village_addBuilding(Village* village, IBuilding* building) {
    if(village->buildingCount < MAX_BUILDINGS) {
        village->buildings[village->buildingCount++] = building;
    }
}

Monster* Monster_create(const char* name, int health, int attack) {
    Monster* monster = (Monster*)malloc(sizeof(Monster));
    strncpy(monster->name, name, MAX_NAME - 1);
    monster->name[MAX_NAME - 1] = '\0';
    monster->m_health = health;
    monster->m_attack = attack;
    return monster;
}

void Monster_destroy(Monster* monster) {
    free(monster);
}

void Monster_takeDamage(Monster* monster, int damage) {
    monster->m_health -= damage;
    if(monster->m_health < 0) {
        monster->m_health = 0;
    }
}

int Monster_attack(Monster* monster) {
    return monster->m_attack;
}

Monster* BasicMonsterFactory_createMonster(int level) {
    char name[MAX_NAME];
    sprintf(name, "Gobelin Niveau %d", level);
    int health = 30 + (level * 10);
    int attack = 5 + (level * 2);
    return Monster_create(name, health, attack);
}

BasicMonsterFactory* BasicMonsterFactory_create(void) {
    BasicMonsterFactory* factory = (BasicMonsterFactory*)malloc(sizeof(BasicMonsterFactory));
    factory->createMonster = BasicMonsterFactory_createMonster;
    return factory;
}

void BasicMonsterFactory_destroy(BasicMonsterFactory* factory) {
    free(factory);
}

static GameEngine* instance = NULL;

GameEngine* GameEngine_getInstance(void) {
    if(instance == NULL) {
        instance = (GameEngine*)malloc(sizeof(GameEngine));
        instance->running = false;
    }
    return instance;
}

void GameEngine_run(GameEngine* engine) {
    engine->running = true;
    
    srand(time(NULL));
    
    printf("=== RPG Village ===\n");
    printf("Choisissez votre classe:\n");
    printf("1. Guerrier\n");
    printf("2. Magicien\n");
    printf("3. Paladin\n");
    
    int classChoice;
    printf("Choix: ");
    if(scanf("%d", &classChoice) != 1) {
        classChoice = 1;
    }
    while(getchar() != '\n');
    
    IHeroClass* heroClass;
    switch(classChoice) {
        case 2:
            heroClass = MagicianClass_create();
            break;
        case 3:
            heroClass = PaladinClass_create();
            break;
        default:
            heroClass = WarriorClass_create();
            break;
    }
    
    Hero* hero = Hero_create("Aventurier", heroClass);
    
    Village* village = Village_create("Village de Depart");
    
    Merchant* merchant = Merchant_create("Marchand");
    Blacksmith* blacksmith = Blacksmith_create("Forgeron");
    Inn* inn = Inn_create("Auberge");
    
    Village_addBuilding(village, (IBuilding*)merchant);
    Village_addBuilding(village, (IBuilding*)blacksmith);
    Village_addBuilding(village, (IBuilding*)inn);
    
    BasicMonsterFactory* factory = BasicMonsterFactory_create();
    
    while(engine->running) {
        printf("\n=== Menu Principal ===\n");
        printf("1. Voir les stats\n");
        printf("2. Visiter le marchand\n");
        printf("3. Visiter le forgeron\n");
        printf("4. Visiter l'auberge\n");
        printf("5. Combattre un monstre\n");
        printf("6. Quitter\n");
        
        int choice;
        printf("Choix: ");
        if(scanf("%d", &choice) != 1) {
            choice = 6;
        }
        while(getchar() != '\n');
        
        switch(choice) {
            case 1:
                Hero_showStats(hero);
                break;
            case 2:
                village->buildings[0]->interact(village->buildings[0], hero);
                break;
            case 3:
                village->buildings[1]->interact(village->buildings[1], hero);
                break;
            case 4:
                village->buildings[2]->interact(village->buildings[2], hero);
                break;
            case 5: {
                Monster* monster = factory->createMonster(1);
                printf("\nUn %s apparait!\n", monster->name);
                
                while(monster->m_health > 0 && hero->m_health > 0) {
                    int heroDamage = Hero_getDamage(hero);
                    Monster_takeDamage(monster, heroDamage);
                    printf("Vous infligez %d degats! Monstre: %d PV\n", heroDamage, monster->m_health);
                    
                    if(monster->m_health > 0) {
                        if(!Hero_attemptDodge(hero)) {
                            int monsterDamage = Monster_attack(monster);
                            int actualDamage = monsterDamage - hero->m_defense;
                            if(actualDamage < 0) actualDamage = 0;
                            hero->m_health -= actualDamage;
                            printf("Le monstre vous inflige %d degats! Votre sante: %d PV\n", actualDamage, hero->m_health);
                        } else {
                            printf("Vous esquivez l'attaque!\n");
                        }
                    }
                }
                
                if(hero->m_health > 0) {
                    printf("Victoire! Vous gagnez 50 pieces d'or!\n");
                    hero->m_money += 50;
                } else {
                    printf("Vous etes mort!\n");
                    engine->running = false;
                }
                
                Monster_destroy(monster);
                break;
            }
            case 6:
                GameEngine_stop(engine);
                break;
        }
    }
    
    BasicMonsterFactory_destroy(factory);
    Merchant_destroy(merchant);
    Blacksmith_destroy(blacksmith);
    Inn_destroy(inn);
    Village_destroy(village);
    Hero_destroy(hero);
    HeroClass_destroy(heroClass);
}

void GameEngine_update(GameEngine* engine) {
    
}

void GameEngine_stop(GameEngine* engine) {
    engine->running = false;
    printf("Au revoir!\n");
}