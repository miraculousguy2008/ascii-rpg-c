#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

// Color codes for console output
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_GRAY    "\033[90m"

// Rozmery mapy
#define MAP_ROWS 10
#define MAP_COLS 20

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
void tryMove(struct Hero *hero, char map[MAP_ROWS][MAP_COLS + 1], int dx, int dy, char *message) {
    int newX = hero->x + dx;
    int newY = hero->y + dy;

    
    if (newX < 0 || newX >= MAP_COLS || newY < 0 || newY >= MAP_ROWS) {
        return;
    }

    char target = map[newY][newX];

    if (target == '#') {
        strcpy(message, "Blocked by a stone wall!");
        return;
    }

    if (target == 'E') {
        strcpy(message, "An enemy blocks the way!");
        return;
    }
    if (target == 'B') {
        strcpy(message, "The Dungeon Boss awaits here!");
        return;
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
            printf(COLOR_YELLOW "Save/Load system will be added maybe)\n" COLOR_RESET);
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