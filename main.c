#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

// Color codes for console output
#define COLOR_RESET  "\033[0m"
#define COLOR_RED    "\033[31m"
#define COLOR_GREEN  "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_CYAN   "\033[36m"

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
    printf("Press any key to return to menu...");
    _getch();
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
    printf("   [2] Load Game (coming in Commit 6)\n");
    printf("   [3] Exit\n");
    printf("\n");
    printf("----------------------------------------\n");
    printf("Press 1, 2 or 3 (no Enter needed)...\n");
}

int main(void) {
    struct Hero player;
    int running = 1;
    while (running) {
        showMainMenu();
        int key = _getch();
        if (key == '1') {
            createHero(&player);
            printHeroStats(&player);
        } else if (key == '2') {
            clearScreen();
            printf(COLOR_YELLOW "Save/Load system will be added later!\n" COLOR_RESET);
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