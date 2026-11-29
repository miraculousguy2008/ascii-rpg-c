#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <time.h>

// farby pre text v terminali
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_GRAY    "\033[90m"

// rozmery mapy, limity a nazov suboru na ukladanie
#define MAP_ROWS 10
#define MAP_COLS 20
#define MSG_SIZE 120
#define ENEMY_TYPE_COUNT 6
#define MAX_LEVEL 6
#define SKILL_COUNT 5
#define QUEST_COUNT 3
#define SAVE_FILE "save.txt"

// potrebne xp na dalsi level
const int XP_TABLE[MAX_LEVEL] = {40, 80, 120, 160, 200, 0};

// zakladna mapa dungeonu
const char DEFAULT_MAP[MAP_ROWS][MAP_COLS + 1] = {
    "####################",
    "#....#....E...#...B#",
    "#....#........#....#",
    "#..H.+........+....#",
    "##+###..####..###+##",
    "#.......#..#.......#",
    "#..E....+E.+....E..#",
    "#.......####.......#",
    "#....E......H...E..#",
    "####################"
};

// povolania hrdinu
enum Profession {
    FIGHTER = 1,
    MAGE = 2,
    ROGUE = 3
};

// struktura hrdinu
struct Hero {
    char name[50];
    enum Profession profession;
    int hp;
    int maxHp;
    int mana;
    int maxMana;
    int attack;
    int defense;
    int level;
    int xp;
    int xpToNext;
    int x;
    int y;
};

// struktura nepriatela
struct Enemy {
    char name[30];
    int hp;
    int maxHp;
    int attack;
    int defense;
    int xpReward;
    int isBoss;
};

// struktura schopnosti
struct Skill {
    char name[25];
    char description[65];
    int manaCost;
    int unlockLevel;
};

// struktura ulohy
struct Quest {
    char title[35];
    char description[65];
    int progress;
    int target;
    int completed;
    int xpReward;
};

// typy nepriatelov (5 beznych a 1 boss)
const struct Enemy ENEMY_TYPES[ENEMY_TYPE_COUNT] = {
    {"Slime",        35,  35,  8,  2,  40, 0},
    {"Goblin",       50,  50, 11,  3,  60, 0},
    {"Skeleton",     65,  65, 14,  4,  80, 0},
    {"Orc Warrior",  85,  85, 17,  5, 110, 0},
    {"Dark Knight", 105, 105, 20,  7, 140, 0},
    {"Shadow Lord", 150, 150, 23,  8, 300, 1}
};

// 5 schopnosti odomykanych od levelu 1 po 5
const struct Skill SKILLS[SKILL_COUNT] = {
    {"Power Strike",  "Heavy blow dealing 1.5x ATK damage",            10, 1},
    {"Healing Light", "Restores 35 + (5 * LVL) HP in battle",          15, 2},
    {"Fireball",      "Magic blast dealing ATK + 12 (ignores DEF)",    20, 3},
    {"Poison Strike", "Hits enemy and deals 8 poison DMG for 3 turns", 15, 4},
    {"Arcane Shield", "Halves incoming enemy damage for 2 turns",      20, 5}
};

// 3 zakladne ulohy prepojene s bojom, mapou a levelmi
const struct Quest DEFAULT_QUESTS[QUEST_COUNT] = {
    {"Monster Hunter", "Defeat 3 enemies in the dungeon (Combat)",     0, 3, 0, 60},
    {"Deep Explorer",  "Find the Eastern Healing Fountain (Map)",      0, 1, 0, 40},
    {"Rising Hero",    "Reach Level 4 to master new skills (Levels)",  1, 4, 0, 80}
};

// vycistenie obrazovky
void clearScreen(void) {
    system("cls");
}

// nazov povolania ako text
const char* getProfessionName(enum Profession prof) {
    switch (prof) {
        case FIGHTER: return "Fighter";
        case MAGE:    return "Mage";
        case ROGUE:   return "Rogue";
        default:      return "Unknown";
    }
}

// skopirovanie zakladnej mapy pre novu hru
void initMap(char map[MAP_ROWS][MAP_COLS + 1]) {
    for (int y = 0; y < MAP_ROWS; y++) {
        strcpy(map[y], DEFAULT_MAP[y]);
    }
}

// nastavenie pociatocnych uloh pre novu hru
void initQuests(struct Quest quests[QUEST_COUNT]) {
    for (int i = 0; i < QUEST_COUNT; i++) {
        quests[i] = DEFAULT_QUESTS[i];
    }
}

// ulozenie hry do suboru save.txt
int saveGame(const struct Hero *hero, char map[MAP_ROWS][MAP_COLS + 1],
             const struct Quest quests[QUEST_COUNT]) {
    FILE *file = fopen(SAVE_FILE, "w");
    if (file == NULL) {
        return 0;
    }
    fprintf(file, "%s\n", hero->name);
    fprintf(file, "%d %d %d %d %d %d %d %d %d %d %d %d\n",
            (int)hero->profession,
            hero->hp, hero->maxHp,
            hero->mana, hero->maxMana,
            hero->attack, hero->defense,
            hero->level, hero->xp, hero->xpToNext,
            hero->x, hero->y);
    for (int y = 0; y < MAP_ROWS; y++) {
        fprintf(file, "%s\n", map[y]);
    }
    for (int i = 0; i < QUEST_COUNT; i++) {
        fprintf(file, "%d %d\n", quests[i].progress, quests[i].completed);
    }
    fclose(file);
    return 1;
}

// nacitanie hry zo suboru save.txt
int loadGame(struct Hero *hero, char map[MAP_ROWS][MAP_COLS + 1],
             struct Quest quests[QUEST_COUNT]) {
    FILE *file = fopen(SAVE_FILE, "r");
    if (file == NULL) {
        return 0;
    }
    if (fgets(hero->name, sizeof(hero->name), file) == NULL) {
        fclose(file);
        return 0;
    }
    hero->name[strcspn(hero->name, "\r\n")] = '\0';
    char line[128];
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return 0;
    }
    int prof = 0;
    int readCount = sscanf(line, "%d %d %d %d %d %d %d %d %d %d %d %d",
                           &prof,
                           &hero->hp, &hero->maxHp,
                           &hero->mana, &hero->maxMana,
                           &hero->attack, &hero->defense,
                           &hero->level, &hero->xp, &hero->xpToNext,
                           &hero->x, &hero->y);
    if (readCount != 12) {
        fclose(file);
        return 0;
    }
    hero->profession = (enum Profession)prof;
    for (int y = 0; y < MAP_ROWS; y++) {
        if (fgets(line, sizeof(line), file) == NULL) {
            fclose(file);
            return 0;
        }
        line[strcspn(line, "\r\n")] = '\0';
        if ((int)strlen(line) < MAP_COLS) {
            fclose(file);
            return 0;
        }
        strncpy(map[y], line, MAP_COLS);
        map[y][MAP_COLS] = '\0';
    }
    initQuests(quests);
    for (int i = 0; i < QUEST_COUNT; i++) {
        if (fgets(line, sizeof(line), file) == NULL) {
            fclose(file);
            return 0;
        }
        if (sscanf(line, "%d %d", &quests[i].progress, &quests[i].completed) != 2) {
            fclose(file);
            return 0;
        }
    }
    fclose(file);
    return 1;
}

// vytvorenie noveho hrdinu
void createHero(struct Hero *hero) {
    clearScreen();
    printf(COLOR_CYAN "====================================\n");
    printf("          CREATE YOUR HERO          \n");
    printf("====================================\n" COLOR_RESET);
    printf("\nEnter hero name: ");
    fgets(hero->name, sizeof(hero->name), stdin);
    hero->name[strcspn(hero->name, "\n")] = '\0';
    if (strlen(hero->name) == 0) {
        strcpy(hero->name, "Adventurer");
    }
    printf("\nChoose your class (press 1, 2 or 3 - no Enter needed):\n");
    printf(COLOR_YELLOW "  [1] Fighter" COLOR_RESET " - HP: 120 | Mana: 40  | ATK: 14 | DEF: 6\n");
    printf(COLOR_CYAN   "  [2] Mage   " COLOR_RESET " - HP: 80  | Mana: 100 | ATK: 10 | DEF: 3\n");
    printf(COLOR_GREEN  "  [3] Rogue  " COLOR_RESET " - HP: 100 | Mana: 60  | ATK: 16 | DEF: 4\n");
    int choice = 0;
    while (choice != '1' && choice != '2' && choice != '3') {
        choice = _getch();
    }
    if (choice == '1') {
        hero->profession = FIGHTER;
        hero->maxHp = 120;
        hero->maxMana = 40;
        hero->attack = 14;
        hero->defense = 6;
    } else if (choice == '2') {
        hero->profession = MAGE;
        hero->maxHp = 80;
        hero->maxMana = 100;
        hero->attack = 10;
        hero->defense = 3;
    } else {
        hero->profession = ROGUE;
        hero->maxHp = 100;
        hero->maxMana = 60;
        hero->attack = 16;
        hero->defense = 4;
    }
    hero->hp = hero->maxHp;
    hero->mana = hero->maxMana;
    hero->level = 1;
    hero->xp = 0;
    hero->xpToNext = XP_TABLE[0];
    hero->x = 1;
    hero->y = 1;
}

// vypis statistik hrdinu pred vstupom do dungeonu
void printHeroStats(const struct Hero *hero) {
    clearScreen();
    printf(COLOR_GREEN "====================================\n");
    printf("           HERO CREATED!            \n");
    printf("====================================\n" COLOR_RESET);
    printf(" Name:        %s\n", hero->name);
    printf(" Class:       %s\n", getProfessionName(hero->profession));
    printf(" Level:       %d (XP: %d/%d)\n", hero->level, hero->xp, hero->xpToNext);
    printf(" HP:          %d/%d\n", hero->hp, hero->maxHp);
    printf(" Mana:        %d/%d\n", hero->mana, hero->maxMana);
    printf(" Attack:      %d\n", hero->attack);
    printf(" Defense:     %d\n", hero->defense);
    printf(" Start Skill: %s (%d Mana)\n", SKILLS[0].name, SKILLS[0].manaCost);
    printf("------------------------------------\n");
    printf("Press any key to enter the dungeon...");
    _getch();
}

// zobrazenie vsetkych schopnosti hrdinu
void showSkillsBook(const struct Hero *hero) {
    clearScreen();
    printf(COLOR_MAGENTA "========================================================\n");
    printf("                     SKILL BOOK                         \n");
    printf("========================================================\n" COLOR_RESET);
    printf(" %s | Level: %d | Mana: %d/%d\n\n",
           hero->name, hero->level, hero->mana, hero->maxMana);
    for (int i = 0; i < SKILL_COUNT; i++) {
        if (hero->level >= SKILLS[i].unlockLevel) {
            printf(" " COLOR_GREEN "[UNLOCKED]" COLOR_RESET " %-14s | "
                   COLOR_CYAN "%2d Mana" COLOR_RESET "\n",
                   SKILLS[i].name, SKILLS[i].manaCost);
            printf("            %s\n\n", SKILLS[i].description);
        } else {
            printf(" " COLOR_GRAY "[LOCKED - LVL %d] %-14s | %2d Mana\n",
                   SKILLS[i].unlockLevel, SKILLS[i].name, SKILLS[i].manaCost);
            printf("            %s" COLOR_RESET "\n\n", SKILLS[i].description);
        }
    }
    printf("--------------------------------------------------------\n");
    printf("Press any key to return to the dungeon...");
    _getch();
}

// zobrazenie zoznamu uloh
void showQuests(const struct Quest quests[QUEST_COUNT]) {
    clearScreen();
    printf(COLOR_YELLOW "========================================================\n");
    printf("                     QUEST JOURNAL                      \n");
    printf("========================================================\n" COLOR_RESET);
    printf("\n");
    for (int i = 0; i < QUEST_COUNT; i++) {
        if (quests[i].completed) {
            printf(" " COLOR_GREEN "[DONE]   " COLOR_RESET " %-16s | Reward: %d XP\n",
                   quests[i].title, quests[i].xpReward);
        } else {
            printf(" " COLOR_YELLOW "[ACTIVE] " COLOR_RESET " %-16s | Progress: %d/%d | Reward: %d XP\n",
                   quests[i].title, quests[i].progress, quests[i].target, quests[i].xpReward);
        }
        printf("           %s\n\n", quests[i].description);
    }
    printf("--------------------------------------------------------\n");
    printf("Press any key to return to the dungeon...");
    _getch();
}

// zvysenie levelu, zlepsenie statistik a odomknutie novej schopnosti
void levelUp(struct Hero *hero) {
    int oldMaxHp = hero->maxHp;
    int oldMaxMana = hero->maxMana;
    int oldAtk = hero->attack;
    int oldDef = hero->defense;
    int hpGain = 0;
    int manaGain = 0;
    int atkGain = 0;
    int defGain = 0;
    switch (hero->profession) {
        case FIGHTER:
            hpGain = 20;
            manaGain = 10;
            atkGain = 3;
            defGain = 2;
            break;
        case MAGE:
            hpGain = 15;
            manaGain = 20;
            atkGain = 4;
            defGain = 2;
            break;
        case ROGUE:
            hpGain = 15;
            manaGain = 12;
            atkGain = 4;
            defGain = 1;
            break;
    }
    hero->level++;
    hero->maxHp += hpGain;
    hero->maxMana += manaGain;
    hero->attack += atkGain;
    hero->defense += defGain;
    hero->hp = hero->maxHp;
    hero->mana = hero->maxMana;
    hero->xpToNext = XP_TABLE[hero->level - 1];
    clearScreen();
    printf(COLOR_YELLOW "====================================================\n");
    printf("                     LEVEL UP!                      \n");
    printf("====================================================\n" COLOR_RESET);
    printf("\n  %s reached " COLOR_GREEN "Level %d" COLOR_RESET "!\n\n", hero->name, hero->level);
    printf("  Max HP:   %d -> " COLOR_GREEN "%d (+%d)\n" COLOR_RESET, oldMaxHp, hero->maxHp, hpGain);
    printf("  Max Mana: %d -> " COLOR_CYAN  "%d (+%d)\n" COLOR_RESET, oldMaxMana, hero->maxMana, manaGain);
    printf("  Attack:   %d -> " COLOR_YELLOW "%d (+%d)\n" COLOR_RESET, oldAtk, hero->attack, atkGain);
    printf("  Defense:  %d -> " COLOR_YELLOW "%d (+%d)\n" COLOR_RESET, oldDef, hero->defense, defGain);
    printf("\n  HP and Mana have been fully restored!\n");
    for (int i = 0; i < SKILL_COUNT; i++) {
        if (SKILLS[i].unlockLevel == hero->level) {
            printf("\n  " COLOR_MAGENTA "NEW SKILL UNLOCKED: %s" COLOR_RESET " (%d Mana)\n",
                   SKILLS[i].name, SKILLS[i].manaCost);
            printf("  -> %s\n", SKILLS[i].description);
        }
    }
    if (hero->level >= MAX_LEVEL) {
        printf("\n  " COLOR_MAGENTA "You have reached the MAXIMUM LEVEL!\n" COLOR_RESET);
    }
    printf("\n----------------------------------------------------\n");
    printf("Press any key to continue...");
    _getch();
}

// pridanie xp a kontrola postupu na dalsi level
void gainXp(struct Hero *hero, int amount) {
    if (hero->level >= MAX_LEVEL) {
        return;
    }
    hero->xp += amount;
    while (hero->level < MAX_LEVEL && hero->xp >= hero->xpToNext) {
        hero->xp -= hero->xpToNext;
        levelUp(hero);
    }
    if (hero->level >= MAX_LEVEL) {
        hero->xp = 0;
    }
}

// kontrola splnenia uloh a pripisanie odmien
void updateQuests(struct Hero *hero, struct Quest quests[QUEST_COUNT]) {
    int changed = 1;
    while (changed) {
        changed = 0;
        if (!quests[2].completed) {
            quests[2].progress = hero->level;
            if (quests[2].progress > quests[2].target) {
                quests[2].progress = quests[2].target;
            }
        }
        for (int i = 0; i < QUEST_COUNT; i++) {
            if (!quests[i].completed && quests[i].progress >= quests[i].target) {
                quests[i].progress = quests[i].target;
                quests[i].completed = 1;
                changed = 1;
                clearScreen();
                printf(COLOR_GREEN "========================================================\n");
                printf("                    QUEST COMPLETED!                    \n");
                printf("========================================================\n" COLOR_RESET);
                printf("\n  Quest:  " COLOR_YELLOW "%s" COLOR_RESET "\n", quests[i].title);
                printf("  Task:   %s\n", quests[i].description);
                printf("  Reward: " COLOR_CYAN "+%d XP" COLOR_RESET "\n\n", quests[i].xpReward);
                printf("--------------------------------------------------------\n");
                printf("Press any key to claim reward...");
                _getch();
                gainXp(hero, quests[i].xpReward);
            }
        }
    }
}

// vyber nepriatela podla pozicie na mape
struct Enemy getEnemyForTile(int x, int y, char tile) {
    if (tile == 'B') {
        return ENEMY_TYPES[5];
    }
    if (x == 3 && y == 6)  return ENEMY_TYPES[0];
    if (x == 10 && y == 1) return ENEMY_TYPES[1];
    if (x == 5 && y == 8)  return ENEMY_TYPES[2];
    if (x == 9 && y == 6)  return ENEMY_TYPES[3];
    if (x == 16 && y == 6) return ENEMY_TYPES[4];
    return ENEMY_TYPES[rand() % 5];
}

// vypocet poskodenia podla utoku a obrany
int calculateDamage(int atk, int def) {
    int bonus = rand() % 3;
    int dmg = (atk + bonus) - def;
    if (dmg < 1) {
        dmg = 1;
    }
    return dmg;
}

// menu na vyber schopnosti v boji
int chooseSkillInCombat(const struct Hero *hero) {
    char notice[80] = "Press 1-5 to cast a skill, or 0/ESC to go back.";
    while (1) {
        clearScreen();
        printf(COLOR_MAGENTA "========================================================\n");
        printf("                     CHOOSE A SKILL                     \n");
        printf("========================================================\n" COLOR_RESET);
        printf(" Your Level: %d | " COLOR_CYAN "Mana: %d/%d" COLOR_RESET "\n\n",
               hero->level, hero->mana, hero->maxMana);
        for (int i = 0; i < SKILL_COUNT; i++) {
            int unlocked = (hero->level >= SKILLS[i].unlockLevel);
            int enoughMana = (hero->mana >= SKILLS[i].manaCost);
            if (!unlocked) {
                printf(" " COLOR_GRAY "[%d] %-14s | LOCKED (Requires LVL %d)\n",
                       i + 1, SKILLS[i].name, SKILLS[i].unlockLevel);
                printf("     %s" COLOR_RESET "\n", SKILLS[i].description);
            } else if (!enoughMana) {
                printf(" " COLOR_RED "[%d] %-14s | %2d Mana (NOT ENOUGH MANA)\n" COLOR_RESET,
                       i + 1, SKILLS[i].name, SKILLS[i].manaCost);
                printf("     " COLOR_GRAY "%s" COLOR_RESET "\n", SKILLS[i].description);
            } else {
                printf(" " COLOR_GREEN "[%d] %-14s" COLOR_RESET " | "
                       COLOR_CYAN "%2d Mana" COLOR_RESET "\n",
                       i + 1, SKILLS[i].name, SKILLS[i].manaCost);
                printf("     %s\n", SKILLS[i].description);
            }
        }
        printf("\n--------------------------------------------------------\n");
        printf(" %s\n", notice);
        printf("--------------------------------------------------------\n");
        printf(" [0/ESC] Cancel and return to combat");
        int key = _getch();
        if (key == '0' || key == 27) {
            return -1;
        }
        if (key >= '1' && key <= '0' + SKILL_COUNT) {
            int idx = key - '1';
            if (hero->level < SKILLS[idx].unlockLevel) {
                snprintf(notice, sizeof(notice),
                         "%s unlocks at Level %d!", SKILLS[idx].name, SKILLS[idx].unlockLevel);
            } else if (hero->mana < SKILLS[idx].manaCost) {
                snprintf(notice, sizeof(notice),
                         "Not enough Mana for %s! Use [3] Defend to recover Mana.", SKILLS[idx].name);
            } else {
                return idx;
            }
        }
    }
}

// vykreslenie obrazovky boja
void drawCombatScreen(const struct Hero *hero, const struct Enemy *enemy,
                      int enemyPoisonTurns, int heroShieldTurns, const char *log) {
    clearScreen();
    if (enemy->isBoss) {
        printf(COLOR_MAGENTA "========================================================\n");
        printf("                      BOSS BATTLE!                      \n");
        printf("========================================================\n" COLOR_RESET);
    } else {
        printf(COLOR_RED "========================================================\n");
        printf("                         COMBAT                         \n");
        printf("========================================================\n" COLOR_RESET);
    }
    printf("\n  " COLOR_RED "ENEMY: %s" COLOR_RESET, enemy->name);
    if (enemyPoisonTurns > 0) {
        printf(" " COLOR_GREEN "[POISONED: %d turns]" COLOR_RESET, enemyPoisonTurns);
    }
    printf("\n  HP: %d/%d | ATK: %d | DEF: %d\n",
           enemy->hp, enemy->maxHp, enemy->attack, enemy->defense);
    printf("\n--------------------------------------------------------\n");
    printf("\n  " COLOR_GREEN "HERO: %s (LVL %d)" COLOR_RESET, hero->name, hero->level);
    if (heroShieldTurns > 0) {
        printf(" " COLOR_CYAN "[SHIELD: %d turns]" COLOR_RESET, heroShieldTurns);
    }
    printf("\n  HP: %d/%d | " COLOR_CYAN "Mana: %d/%d" COLOR_RESET " | ATK: %d | DEF: %d\n",
           hero->hp, hero->maxHp, hero->mana, hero->maxMana,
           hero->attack, hero->defense);
    printf("\n--------------------------------------------------------\n");
    printf("  %s\n", log);
    printf("--------------------------------------------------------\n");
    printf("  [1] Attack\n");
    printf("  [2] Use Skill (5 abilities)\n");
    printf("  [3] Defend (2x DEF this turn, +15 Mana)\n");
    printf("  [4] Run Away\n");
    printf("--------------------------------------------------------\n");
    printf("Choose your action (1, 2, 3 or 4)...");
}

// obrazovka vyhry po porazeni bossa
void showVictoryScreen(const struct Hero *hero, const struct Quest quests[QUEST_COUNT]) {
    int doneCount = 0;
    for (int i = 0; i < QUEST_COUNT; i++) {
        if (quests[i].completed) {
            doneCount++;
        }
    }
    clearScreen();
    printf(COLOR_YELLOW "====================================================\n");
    printf("               VICTORY! DUNGEON CLEARED             \n");
    printf("====================================================\n" COLOR_RESET);
    printf("\n  Congratulations, %s!\n", hero->name);
    printf("  You defeated the Shadow Lord and escaped the dungeon.\n");
    printf("  Final Level: %d | ATK: %d | DEF: %d\n",
           hero->level, hero->attack, hero->defense);
    printf("  Quests Completed: %d/%d\n\n", doneCount, QUEST_COUNT);
    printf("Press any key to return to Main Menu...");
    _getch();
}

// tahovy boj (vracia 1 = vyhra, 0 = prehra, 2 = utek)
int startCombat(struct Hero *hero, struct Enemy enemy) {
    char log[320];
    int enemyPoisonTurns = 0;
    int heroShieldTurns = 0;
    snprintf(log, sizeof(log), "A wild %s blocks your path!", enemy.name);
    while (hero->hp > 0 && enemy.hp > 0) {
        drawCombatScreen(hero, &enemy, enemyPoisonTurns, heroShieldTurns, log);
        int key = 0;
        while (key != '1' && key != '2' && key != '3' && key != '4') {
            key = _getch();
        }
        int defending = 0;
        char heroAction[130] = "";
        char poisonNote[60] = "";
        char enemyAction[100] = "";
        if (key == '1') {
            int heroDmg = calculateDamage(hero->attack, enemy.defense);
            enemy.hp -= heroDmg;
            if (enemy.hp < 0) enemy.hp = 0;
            snprintf(heroAction, sizeof(heroAction),
                     "You hit %s for %d DMG!", enemy.name, heroDmg);
        } else if (key == '2') {
            int skillIdx = chooseSkillInCombat(hero);
            if (skillIdx == -1) {
                continue;
            }
            hero->mana -= SKILLS[skillIdx].manaCost;
            if (skillIdx == 0) {
                int strongAtk = (hero->attack * 3) / 2;
                int dmg = calculateDamage(strongAtk, enemy.defense);
                enemy.hp -= dmg;
                if (enemy.hp < 0) enemy.hp = 0;
                snprintf(heroAction, sizeof(heroAction),
                         "Power Strike hits %s for %d DMG!", enemy.name, dmg);
            } else if (skillIdx == 1) {
                int heal = 35 + (hero->level * 5);
                hero->hp += heal;
                if (hero->hp > hero->maxHp) {
                    hero->hp = hero->maxHp;
                }
                snprintf(heroAction, sizeof(heroAction),
                         "Healing Light restores %d HP!", heal);
            } else if (skillIdx == 2) {
                int dmg = hero->attack + 12 + (rand() % 4);
                enemy.hp -= dmg;
                if (enemy.hp < 0) enemy.hp = 0;
                snprintf(heroAction, sizeof(heroAction),
                         "Fireball burns %s for %d true DMG!", enemy.name, dmg);
            } else if (skillIdx == 3) {
                int dmg = calculateDamage(hero->attack, enemy.defense);
                enemy.hp -= dmg;
                if (enemy.hp < 0) enemy.hp = 0;
                enemyPoisonTurns = 3;
                snprintf(heroAction, sizeof(heroAction),
                         "Poison Strike deals %d DMG & poisons %s!", dmg, enemy.name);
            } else if (skillIdx == 4) {
                heroShieldTurns = 2;
                snprintf(heroAction, sizeof(heroAction),
                         "Arcane Shield activated (50%% less DMG for 2 turns)!");
            }
        } else if (key == '3') {
            defending = 1;
            hero->mana += 15;
            if (hero->mana > hero->maxMana) {
                hero->mana = hero->maxMana;
            }
            snprintf(heroAction, sizeof(heroAction),
                     "You defend (+15 Mana)!");
        } else if (key == '4') {
            if (enemy.isBoss) {
                snprintf(log, sizeof(log),
                         "You cannot run away from the %s!", enemy.name);
                continue;
            }
            return 2;
        }
        if (enemy.hp <= 0) {
            snprintf(log, sizeof(log),
                     "%s %s defeated! (+%d XP)", heroAction, enemy.name, enemy.xpReward);
            drawCombatScreen(hero, &enemy, enemyPoisonTurns, heroShieldTurns, log);
            printf("\n\n" COLOR_GREEN "  VICTORY! Press any key to continue..." COLOR_RESET);
            _getch();
            return 1;
        }
        if (enemyPoisonTurns > 0) {
            int poisonDmg = 8;
            enemy.hp -= poisonDmg;
            if (enemy.hp < 0) enemy.hp = 0;
            enemyPoisonTurns--;
            snprintf(poisonNote, sizeof(poisonNote), " Poison deals %d DMG.", poisonDmg);
            if (enemy.hp <= 0) {
                snprintf(log, sizeof(log),
                         "%s%s %s fell to poison! (+%d XP)",
                         heroAction, poisonNote, enemy.name, enemy.xpReward);
                drawCombatScreen(hero, &enemy, enemyPoisonTurns, heroShieldTurns, log);
                printf("\n\n" COLOR_GREEN "  VICTORY! Press any key to continue..." COLOR_RESET);
                _getch();
                return 1;
            }
        }
        int currentDef = defending ? (hero->defense * 2) : hero->defense;
        int enemyDmg = calculateDamage(enemy.attack, currentDef);
        if (heroShieldTurns > 0) {
            enemyDmg /= 2;
            if (enemyDmg < 1) enemyDmg = 1;
            heroShieldTurns--;
        }
        hero->hp -= enemyDmg;
        if (hero->hp < 0) hero->hp = 0;
        snprintf(enemyAction, sizeof(enemyAction),
                 " %s hits for %d DMG!", enemy.name, enemyDmg);
        snprintf(log, sizeof(log), "%s%s%s", heroAction, poisonNote, enemyAction);
        if (hero->hp <= 0) {
            drawCombatScreen(hero, &enemy, enemyPoisonTurns, heroShieldTurns, log);
            printf("\n\n" COLOR_RED "  YOU DIED! Game Over. Press any key..." COLOR_RESET);
            _getch();
            return 0;
        }
    }
    return 0;
}

// vykreslenie rozhrania a 2d mapy
void drawGame(const struct Hero *hero, char map[MAP_ROWS][MAP_COLS + 1],
              const struct Quest quests[QUEST_COUNT], const char *message) {
    clearScreen();
    int questsDone = 0;
    for (int i = 0; i < QUEST_COUNT; i++) {
        if (quests[i].completed) {
            questsDone++;
        }
    }
    printf(COLOR_CYAN "================================================================\n" COLOR_RESET);
    if (hero->level >= MAX_LEVEL) {
        printf(" %s (%s) | LVL: %d (MAX) | Quests: %d/%d\n",
               hero->name, getProfessionName(hero->profession),
               hero->level, questsDone, QUEST_COUNT);
    } else {
        printf(" %s (%s) | LVL: %d | XP: %d/%d | Quests: %d/%d\n",
               hero->name, getProfessionName(hero->profession),
               hero->level, hero->xp, hero->xpToNext, questsDone, QUEST_COUNT);
    }
    printf(" " COLOR_RED "HP: %d/%d" COLOR_RESET " | "
           COLOR_CYAN "Mana: %d/%d" COLOR_RESET " | ATK: %d | DEF: %d\n",
           hero->hp, hero->maxHp, hero->mana, hero->maxMana,
           hero->attack, hero->defense);
    printf(COLOR_CYAN "================================================================\n\n" COLOR_RESET);
    for (int y = 0; y < MAP_ROWS; y++) {
        printf("                     ");
        for (int x = 0; x < MAP_COLS; x++) {
            if (x == hero->x && y == hero->y) {
                printf(COLOR_YELLOW "@" COLOR_RESET);
            } else {
                char tile = map[y][x];
                if (tile == '#') {
                    printf(COLOR_GRAY "#" COLOR_RESET);
                } else if (tile == '+') {
                    printf(COLOR_CYAN "+" COLOR_RESET);
                } else if (tile == 'H') {
                    printf(COLOR_GREEN "H" COLOR_RESET);
                } else if (tile == 'E') {
                    printf(COLOR_RED "E" COLOR_RESET);
                } else if (tile == 'B') {
                    printf(COLOR_MAGENTA "B" COLOR_RESET);
                } else {
                    printf("%c", tile);
                }
            }
        }
        printf("\n");
    }
    printf("\n" COLOR_GRAY " Legend: " COLOR_RESET);
    printf(COLOR_YELLOW "@" COLOR_RESET " Hero  ");
    printf(COLOR_GRAY "#" COLOR_RESET " Wall  ");
    printf(COLOR_CYAN "+" COLOR_RESET " Door  ");
    printf(COLOR_GREEN "H" COLOR_RESET " Fountain  ");
    printf(COLOR_RED "E" COLOR_RESET " Enemy  ");
    printf(COLOR_MAGENTA "B" COLOR_RESET " Boss\n");
    printf("----------------------------------------------------------------\n");
    printf(" Status: %s\n", message);
    printf("----------------------------------------------------------------\n");
    printf(" [W/A/S/D] Move | [K] Skills | [J] Quests | [F] Save | [Q] Menu\n");
}

// pohyb hraca po mape a interakcia s polickami
int tryMove(struct Hero *hero, char map[MAP_ROWS][MAP_COLS + 1],
            struct Quest quests[QUEST_COUNT], int dx, int dy, char *message) {
    int newX = hero->x + dx;
    int newY = hero->y + dy;
    if (newX < 0 || newX >= MAP_COLS || newY < 0 || newY >= MAP_ROWS) {
        return 1;
    }
    char target = map[newY][newX];
    if (target == '#') {
        strcpy(message, "Blocked by a stone wall!");
        return 1;
    }
    if (target == 'E' || target == 'B') {
        struct Enemy enemy = getEnemyForTile(newX, newY, target);
        int result = startCombat(hero, enemy);
        if (result == 1) {
            map[newY][newX] = '.';
            hero->x = newX;
            hero->y = newY;
            if (quests[0].progress < quests[0].target) {
                quests[0].progress++;
            }
            gainXp(hero, enemy.xpReward);
            updateQuests(hero, quests);
            if (enemy.isBoss) {
                showVictoryScreen(hero, quests);
                return 0;
            }
            snprintf(message, MSG_SIZE, "Defeated %s! Gained %d XP.", enemy.name, enemy.xpReward);
        } else if (result == 0) {
            return 0;
        } else {
            snprintf(message, MSG_SIZE, "You escaped from %s!", enemy.name);
        }
        return 1;
    }
    hero->x = newX;
    hero->y = newY;
    if (target == 'H') {
        hero->hp = hero->maxHp;
        hero->mana = hero->maxMana;
        strcpy(message, "You drank from the Healing Fountain! HP & Mana restored.");
        if (newX == 12 && newY == 8) {
            quests[1].progress = 1;
            updateQuests(hero, quests);
        }
    } else if (target == '+') {
        strcpy(message, "You walk through a doorway.");
    } else {
        strcpy(message, "You explore the dark dungeon...");
    }
    return 1;
}

// hlavna herna slucka na mape
void gameLoop(struct Hero *hero, char map[MAP_ROWS][MAP_COLS + 1],
              struct Quest quests[QUEST_COUNT], const char *startMessage) {
    char message[MSG_SIZE];
    snprintf(message, sizeof(message), "%s", startMessage);
    int inGame = 1;
    while (inGame) {
        drawGame(hero, map, quests, message);
        int key = _getch();
        if (key == 'w' || key == 'W') {
            inGame = tryMove(hero, map, quests, 0, -1, message);
        } else if (key == 's' || key == 'S') {
            inGame = tryMove(hero, map, quests, 0, 1, message);
        } else if (key == 'a' || key == 'A') {
            inGame = tryMove(hero, map, quests, -1, 0, message);
        } else if (key == 'd' || key == 'D') {
            inGame = tryMove(hero, map, quests, 1, 0, message);
        } else if (key == 'k' || key == 'K') {
            showSkillsBook(hero);
        } else if (key == 'j' || key == 'J') {
            showQuests(quests);
        } else if (key == 'f' || key == 'F') {
            if (saveGame(hero, map, quests)) {
                strcpy(message, "Game saved to save.txt!");
            } else {
                strcpy(message, "Error: could not write to save.txt!");
            }
        } else if (key == 'q' || key == 'Q' || key == 27) {
            inGame = 0;
        }
    }
}

// hlavne menu hry
void showMainMenu(void) {
    clearScreen();
    printf(COLOR_YELLOW);
    printf("========================================\n");
    printf("      DUNGEON OF SHADOWS (ASCII RPG)    \n");
    printf("========================================\n");
    printf(COLOR_RESET);
    printf("\n");
    printf("   [1] New Game\n");
    printf("   [2] Load Game\n");
    printf("   [3] Exit\n");
    printf("\n");
    printf("----------------------------------------\n");
    printf("Press 1, 2 or 3 (no Enter needed)...\n");
}

// vstupny bod programu
int main(void) {
    srand((unsigned int)time(NULL));
    struct Hero player;
    char map[MAP_ROWS][MAP_COLS + 1];
    struct Quest quests[QUEST_COUNT];
    int running = 1;
    while (running) {
        showMainMenu();
        int key = _getch();
        if (key == '1') {
            createHero(&player);
            printHeroStats(&player);
            initMap(map);
            initQuests(quests);
            gameLoop(&player, map, quests, "Welcome! Press [J] for quests, [K] for skills, [F] to save.");
        } else if (key == '2') {
            if (loadGame(&player, map, quests)) {
                gameLoop(&player, map, quests, "Game loaded from save.txt!");
            } else {
                clearScreen();
                printf(COLOR_RED "No valid save file (save.txt) found!\n" COLOR_RESET);
                printf("Start a New Game and press [F] to save first.\n\n");
                printf("Press any key to return to menu...");
                _getch();
            }
        } else if (key == '3' || key == 27) {
            running = 0;
        }
    }
    clearScreen();
    printf("Thanks for playing! Goodbye.\n");
    return 0;
}