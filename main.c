#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

# define INV_SIZE 60
# define CH_MAX 10

enum Attributes {STR, DEX, CON, INT, WIS, CHA};
const char *Attributes_name(enum Attributes value) {
    switch (value) {
        case STR:    return "STR";
        case DEX:    return "DEX";
        case CON:    return "CON";
        case INT:    return "INT";
        case WIS:    return "WIS";
        case CHA:    return "CHA";
        default:     return "Unknown";
    }
}
int Attributes_value(char *name) {
    for (int i = STR; i <= CHA; i++) {
        if (strcmp(name, Attributes_name(i)) == 0) {
            return i;
        }
    }
    printf("Error: Attribute '%s' not found\n", name);
    return -1;
}

typedef struct Character {
    // Attributes
    int attributeScore[6];
    int attributeLevelModifier[6];
    int attributeModifier[6];
    int attributeCheckBonus[6];
    int inventory[INV_SIZE];
    int standard_inventory;
    int encumbering_inventory;
    int unencumbering_inventory;
    int level;
} TCharacter;

int roll(int, int);
void rollAttributeScore(TCharacter *);
void setAttributeLevelModifier(TCharacter *);
void setAttributeModifier(TCharacter *);
void setAttributeCheckBonus(TCharacter *);
bool attributeCheck(TCharacter *,char *, int);
void characterSheet(TCharacter *);
void setInventory(TCharacter *);
TCharacter createCharacter();

int main(void) {
    srand(time(NULL));
    TCharacter character[CH_MAX];
    character[0] = createCharacter();
    character[1] = createCharacter();

    characterSheet(&character[0]);
    attributeCheck(&character[0], "STR", 15);
    characterSheet(&character[1]);
    attributeCheck(&character[1], "DEX", 15);

    return 0;
}

int roll(int rolls, int die) {
    int sum = 0;
    for (int i = 0; i < rolls; i++) {
        sum += (rand() % die) +1;
    }
    return sum;
}

void rollAttributeScore(TCharacter *PC) {
    printf("Rolling Attributes\n");
    PC->attributeScore[STR] = roll(3, 6);
    PC->attributeScore[DEX] = roll(3, 6);
    PC->attributeScore[CON] = roll(3, 6);
    PC->attributeScore[INT] = roll(3, 6);
    PC->attributeScore[WIS] = roll(3, 6);
    PC->attributeScore[CHA] = roll(3, 6);
}

void setAttributeLevelModifier(TCharacter *PC) {
    // assign level 1
    PC->level = 1; // to be put into its own function
    // assign primary and secondary attr. modifiers based on level
    printf("Choose primary attributes,\n");
    printf("STR = %d\n", STR);
    printf("DEX = %d\n", DEX);
    printf("CON = %d\n", CON);
    printf("INT = %d\n", INT);
    printf("WIS = %d\n", WIS);
    printf("CHA = %d\n", CHA);
    printf("e.g.: choosing \"1 2\" selects STR & DEX: ");
    int attr1 = 0, attr2 = 0;
    scanf("%d %d", &attr1, &attr2);
    for (int i = STR; i <= CHA; i++) {
        if (i == (attr1-1) || i == (attr2-1)) {
            PC->attributeLevelModifier[i] = PC->level;
        } else {
            PC->attributeLevelModifier[i] = (int)((PC->level)/2);
        }
    }
}

void setAttributeModifier(TCharacter *PC) {
    for (int a = STR; a <= CHA; a++) {
        switch (PC->attributeScore[a]) {
            case 1:
                PC->attributeModifier[a] = -4;
                break;
            case 2:
            case 3:
                PC->attributeModifier[a] = -3;
                break;
            case 4:
            case 5:
                PC->attributeModifier[a] = -2;
                break;
            case 6:
            case 7:
            case 8:
                PC->attributeModifier[a] = -1;
                break;
            case 9:
            case 10:
            case 11:
            case 12:
                PC->attributeModifier[a] = 0;
                break;
            case 13:
            case 14:
            case 15:
                PC->attributeModifier[a] = 1;
                break;
            case 16:
            case 17:
                PC->attributeModifier[a] = 2;
            case 18:
                PC->attributeModifier[a] = 3;
        }
    }
}

void setAttributeCheckBonus(TCharacter *PC) {
    for (int a = STR; a <= CHA; a++) {
        PC->attributeCheckBonus[a] = PC->attributeModifier[a] + PC->attributeLevelModifier[a];
    }
}

// todo: contested attribute check
// critical rolls
// advantage & disadvantage
bool attributeCheck(TCharacter *PC, char *attribute,  int difficultyClass) {
    int a = Attributes_value(attribute);
    int check_roll = roll(1,20);
    int check = check_roll + PC->attributeCheckBonus[a];
    if (check >= difficultyClass) {
        printf("You rolled %d (%d+%d) and WON a %s check against %d\n",
            check, check_roll, PC->attributeCheckBonus[a], attribute, difficultyClass);
        return true;
    } else {
        printf("You rolled %d (%d+%d) and LOST a %s check against %d\n",
            check, check_roll, PC->attributeCheckBonus[a], attribute, difficultyClass);
        return false;
    }
}

void characterSheet(TCharacter *PC) {
    printf("Character Sheet\n");
    printf("Level = %d\n", PC->level);
    for (int a = STR; a <= CHA; a++) {
        printf("%s check bonus = %d = [mod: %d (score: %d)] + [level mod:%d]\n",
            Attributes_name(a), PC->attributeCheckBonus[a], PC->attributeModifier[a],
            PC->attributeScore[a], PC->attributeLevelModifier[a]);
    }
}

void setInventory(TCharacter *PC) {
    PC->standard_inventory = PC->attributeCheckBonus[STR] + 10;
    PC->encumbering_inventory = 0;
    PC->unencumbering_inventory = 0;
}

TCharacter createCharacter() {
    TCharacter ch;
    TCharacter *Pch = &ch;
    rollAttributeScore(Pch);
    setAttributeLevelModifier(Pch);
    setAttributeModifier(Pch);
    setAttributeCheckBonus(Pch);
    setInventory(Pch);
    return ch;
}
