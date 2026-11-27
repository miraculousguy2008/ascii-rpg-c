#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <time.h>

// Color codes for console output
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_GRAY    "\033[90m"

// Konštanty pre rozmery mapy a veľkosť správy
#define MAP_ROWS 10
#define MAP_COLS 20
#define MSG_SIZE 120
#define ENEMY_TYPE_COUNT 6

// Predvolená mapa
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

// Enum pre profesie hrdinu
enum Profession {
    FIGHTER = 1,
    MAGE = 2,
    ROGUE = 3
};

// Structura udajov pre hrdinu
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

// Structura udajov pre nepriateľa
struct Enemy {
    char name[30];
    int hp;
    int maxHp;
    int attack;
    int defense;
    int xpReward;
    int isBoss;
};

// Pole typov nepriateľov
const struct Enemy ENEMY_TYPES[ENEMY_TYPE_COUNT] = {
    {"Slime",        35,  35,  8,  2,  40, 0},
    {"Goblin",       50,  50, 11,  3,  60, 0},
    {"Skeleton",     65,  65, 14,  4,  80, 0},
    {"Orc Warrior",  85,  85, 17,  5, 110, 0},
    {"Dark Knight", 105, 105, 20,  7, 140, 0},
    {"Shadow Lord", 150, 150, 23,  8, 300, 1}
};

// Vymazanie obrazovky terminalu
void clearScreen(void) {
    system("cls");
}

// Funkcia na získanie názvu profesie podľa enumu
const char* getProfessionName(enum Profession prof) {
    switch (prof) {
        case FIGHTER: return "Fighter";
        case MAGE:    return "Mage";
        case ROGUE:   return "Rogue";
        default:      return "Unknown";
    }
}

// Funkcia na inicializaciu mapy
void initMap(char map[MAP_ROWS][MAP_COLS + 1]) {
    for (int y = 0; y < MAP_ROWS; y++) {
        strcpy(map[y], DEFAULT_MAP[y]);
    }
}

// Funkcia na vytvorenie hrdinu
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
    hero->xpToNext = 100;
    hero->x = 1;
    hero->y = 1;
}

// Funkcia na zobrazenie štatistík hrdinu
void printHeroStats(const struct Hero *hero) {
    clearScreen();
    printf(COLOR_GREEN "====================================\n");
    printf("           HERO CREATED!            \n");
    printf("====================================\n" COLOR_RESET);
    printf(" Name:       %s\n", hero->name);
    printf(" Class:      %s\n", getProfessionName(hero->profession));
    printf(" Level:      %d (XP: %d/%d)\n", hero->level, hero->xp, hero->xpToNext);
    printf(" HP:         %d/%d\n", hero->hp, hero->maxHp);
    printf(" Mana:       %d/%d\n", hero->mana, hero->maxMana);
    printf(" Attack:     %d\n", hero->attack);
    printf(" Defense:    %d\n", hero->defense);
    printf("------------------------------------\n");
    printf("Press any key to enter the dungeon...");
    _getch();
}

// Funkcia na získanie nepriateľa podľa súradníc a typu dlaždice
struct Enemy getEnemyForTile(int x, int y, char tile) {
    if (tile == 'B') {
        return ENEMY_TYPES[5]; // Shadow Lord 
    }
    if (x == 3 && y == 6)  return ENEMY_TYPES[0]; // Slime
    if (x == 10 && y == 1) return ENEMY_TYPES[1]; // Goblin
    if (x == 5 && y == 8)  return ENEMY_TYPES[2]; // Skeleton
    if (x == 9 && y == 6)  return ENEMY_TYPES[3]; // Orc Warrior
    if (x == 16 && y == 6) return ENEMY_TYPES[4]; // Dark Knight
    return ENEMY_TYPES[rand() % 5];
}

int calculateDamage(int atk, int def) {
    int bonus = rand() % 3;
    int dmg = (atk + bonus) - def;
    if (dmg < 1) {
        dmg = 1;
    }
    return dmg;
}

// Funkcia na vykreslenie bojového obrazovky
void drawCombatScreen(const struct Hero *hero, const struct Enemy *enemy, const char *log) {
    clearScreen();
    if (enemy->isBoss) {
        printf(COLOR_MAGENTA "====================================================\n");
        printf("                    BOSS BATTLE!                    \n");
        printf("====================================================\n" COLOR_RESET);
    } else {
        printf(COLOR_RED "====================================================\n");
        printf("                       COMBAT                       \n");
        printf("====================================================\n" COLOR_RESET);
    }

    printf("\n  " COLOR_RED "ENEMY: %s" COLOR_RESET "\n", enemy->name);
    printf("  HP: %d/%d | ATK: %d | DEF: %d\n",
           enemy->hp, enemy->maxHp, enemy->attack, enemy->defense);

    printf("\n----------------------------------------------------\n");

    printf("\n  " COLOR_GREEN "HERO: %s (LVL %d)" COLOR_RESET "\n", hero->name, hero->level);
    printf("  HP: %d/%d | " COLOR_CYAN "Mana: %d/%d" COLOR_RESET " | ATK: %d | DEF: %d\n",
           hero->hp, hero->maxHp, hero->mana, hero->maxMana,
           hero->attack, hero->defense);

    printf("\n----------------------------------------------------\n");
    printf("  %s\n", log);
    printf("----------------------------------------------------\n");
    printf("  [1] Attack\n");
    printf("  [2] Defend (2x DEF this turn, +10 Mana)\n");
    printf("  [3] Run Away\n");
    printf("----------------------------------------------------\n");
    printf("Choose your action (1, 2 or 3)...");
}

// Funkcia na zobrazenie obrazovky víťazstva
void showVictoryScreen(const struct Hero *hero) {
    clearScreen();
    printf(COLOR_YELLOW "====================================================\n");
    printf("               VICTORY! DUNGEON CLEARED             \n");
    printf("====================================================\n" COLOR_RESET);
    printf("\n  Congratulations, %s!\n", hero->name);
    printf("  You defeated the Shadow Lord and escaped the dungeon.\n");
    printf("  Final Level: %d | Total XP: %d\n\n", hero->level, hero->xp);
    printf("Press any key to return to Main Menu...");
    _getch();
}

// Funkcia na spustenie boja medzi hrdinom a nepriateľom
int startCombat(struct Hero *hero, struct Enemy enemy) {
    char log[200];
    snprintf(log, sizeof(log), "A wild %s blocks your path!", enemy.name);

    while (hero->hp > 0 && enemy.hp > 0) {
        drawCombatScreen(hero, &enemy, log);

        int key = 0;
        while (key != '1' && key != '2' && key != '3') {
            key = _getch();
        }

        int defending = 0;
        char heroAction[100] = "";

        if (key == '1') {
            int heroDmg = calculateDamage(hero->attack, enemy.defense);
            enemy.hp -= heroDmg;
            if (enemy.hp < 0) enemy.hp = 0;
            snprintf(heroAction, sizeof(heroAction),
                     "You hit %s for %d DMG!", enemy.name, heroDmg);
        } else if (key == '2') {
            defending = 1;
            hero->mana += 10;
            if (hero->mana > hero->maxMana) {
                hero->mana = hero->maxMana;
            }
            snprintf(heroAction, sizeof(heroAction),
                     "You raise your guard (+10 Mana)!");
        } else if (key == '3') {
            if (enemy.isBoss) {
                snprintf(log, sizeof(log),
                         "You cannot run away from the %s!", enemy.name);
                continue; 
            }
            return 2; 
        }

        if (enemy.hp <= 0) {
            hero->xp += enemy.xpReward;
            snprintf(log, sizeof(log),
                     "%s %s defeated! (+%d XP)", heroAction, enemy.name, enemy.xpReward);
            drawCombatScreen(hero, &enemy, log);
            printf("\n\n" COLOR_GREEN "  VICTORY! Press any key to continue..." COLOR_RESET);
            _getch();
            return 1;
        }

        int currentDef = defending ? (hero->defense * 2) : hero->defense;
        int enemyDmg = calculateDamage(enemy.attack, currentDef);
        hero->hp -= enemyDmg;
        if (hero->hp < 0) hero->hp = 0;

        snprintf(log, sizeof(log),
                 "%s %s hits back for %d DMG!", heroAction, enemy.name, enemyDmg);

        if (hero->hp <= 0) {
            drawCombatScreen(hero, &enemy, log);
            printf("\n\n" COLOR_RED "  YOU DIED! Game Over. Press any key..." COLOR_RESET);
            _getch();
            return 0;
        }
    }

    return 0;
}

// Funkcia na vykreslenie hry
void drawGame(const struct Hero *hero, char map[MAP_ROWS][MAP_COLS + 1], const char *message) {
    clearScreen();

    printf(COLOR_CYAN "====================================================\n" COLOR_RESET);
    printf(" %s (%s) | LVL: %d | XP: %d/%d\n",
           hero->name, getProfessionName(hero->profession),
           hero->level, hero->xp, hero->xpToNext);
    printf(" " COLOR_RED "HP: %d/%d" COLOR_RESET " | "
           COLOR_CYAN "Mana: %d/%d" COLOR_RESET " | ATK: %d | DEF: %d\n",
           hero->hp, hero->maxHp, hero->mana, hero->maxMana,
           hero->attack, hero->defense);
    printf(COLOR_CYAN "====================================================\n\n" COLOR_RESET);

    for (int y = 0; y < MAP_ROWS; y++) {
        printf("               "); 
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
    printf("----------------------------------------------------\n");
    printf(" Status: %s\n", message);
    printf("----------------------------------------------------\n");
    printf(" Controls: [W/A/S/D] Move | [Q/ESC] Main Menu\n");
}

// Funkcia na pokus o pohyb hrdinu
int tryMove(struct Hero *hero, char map[MAP_ROWS][MAP_COLS + 1], int dx, int dy, char *message) {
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

            if (enemy.isBoss) {
                showVictoryScreen(hero);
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
    } else if (target == '+') {
        strcpy(message, "You walk through a doorway.");
    } else {
        strcpy(message, "You explore the dark dungeon...");
    }

    return 1;
}

// Hlavná herná slučka
void gameLoop(struct Hero *hero, char map[MAP_ROWS][MAP_COLS + 1]) {
    char message[120] = "Welcome to the Dungeon! Use W, A, S, D to explore.";
    int inGame = 1;

    while (inGame) {
        drawGame(hero, map, message);
        int key = _getch();

        if (key == 'w' || key == 'W') {
            tryMove(hero, map, 0, -1, message);
        } else if (key == 's' || key == 'S') {
            tryMove(hero, map, 0, 1, message);
        } else if (key == 'a' || key == 'A') {
            tryMove(hero, map, -1, 0, message);
        } else if (key == 'd' || key == 'D') {
            tryMove(hero, map, 1, 0, message);
        } else if (key == 'q' || key == 'Q' || key == 27) {
            inGame = 0;
        }
    }
}

// Funkcia na zobrazenie hlavného menu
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

int main(void) {
    srand((unsigned int)time(NULL));

    struct Hero player;
    char map[MAP_ROWS][MAP_COLS + 1];
    int running = 1;

    while (running) {
        showMainMenu();
        int key = _getch();

        if (key == '1') {
            createHero(&player);
            printHeroStats(&player);
            initMap(map);
            gameLoop(&player, map);
        } else if (key == '2') {
            clearScreen();
            printf(COLOR_YELLOW "Save/Load system will be added\n" COLOR_RESET);
            printf("Press any key to go back...");
            _getch();
        } else if (key == '3' || key == 27) {
            running = 0;
        }
    }

    clearScreen();
    printf("Thanks for playing! Goodbye.\n");
    return 0;
}