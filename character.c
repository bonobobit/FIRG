#include "character.h"
#include "dice.h"
# include <stdio.h>
# include <string.h>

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

void rollAttributeScore(TCharacter *PC) {
    printf("Rolling Attributes\n");
    PC->attributeScore[STR] = roll(3, 6);
    PC->attributeScore[DEX] = roll(3, 6);
    PC->attributeScore[CON] = roll(3, 6);
    PC->attributeScore[INT] = roll(3, 6);
    PC->attributeScore[WIS] = roll(3, 6);
    PC->attributeScore[CHA] = roll(3, 6);
}

void createAttributeLevelModifier(TCharacter *PC) {
    // assign level 1
    PC->level = 1; // to be put into its own function
    printf("Choose primary attributes,\n");
    printf("STR = %d\n", STR+1);
    printf("DEX = %d\n", DEX+1);
    printf("CON = %d\n", CON+1);
    printf("INT = %d\n", INT+1);
    printf("WIS = %d\n", WIS+1);
    printf("CHA = %d\n", CHA+1);
    printf("e.g.: choosing \"1 2\" selects STR & DEX: ");
    int attr1 = 0, attr2 = 0;
    scanf("%d %d", &attr1, &attr2);
    PC->primary[0] = attr1-1;
    PC->primary[1] = attr2-1;
    updateAttributeLevelModifier(PC);
}

void updateAttributeLevelModifier(TCharacter *PC) {
    for (int i = STR; i <= CHA; i++) {
        if (i == (PC->primary[0]) || i == (PC->primary[1])) {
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
                break;
            case 18:
                PC->attributeModifier[a] = 3;
                break;
            default:
                printf("Error: attribute modifier value %d not recognized\n", a);
        }
    }
}

void setAttributeCheckBonus(TCharacter *PC) {
    for (int a = STR; a <= CHA; a++) {
        PC->attributeCheckBonus[a] = PC->attributeModifier[a] + PC->attributeLevelModifier[a];
    }
}

// todo: contested attribute check
// todo: critical rolls
// todo: advantage & disadvantage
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
    printf("**Character Sheet**\n");
    printf("Level = %d\n", PC->level);
    printf("HP = %d\n", PC->hitPoints);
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

void setHitPoints(TCharacter *PC) {
    PC->hitPoints = 0;
    hitDice(PC);
}

void levelup(TCharacter *PC) {
    PC->level += 1;
    puts("Level Up!");
    hitDice(PC);
    updateAttributeLevelModifier(PC);
    setAttributeCheckBonus(PC);
    characterSheet(PC);
}

void earnExperience(TCharacter *PC, int amount) {
    PC->experience += amount;
    switch (PC->level) {
        case 1:
            if (PC->experience >= 2000) {
                levelup(PC);
            } else
                break;
        case 2:
            if (PC->experience >= 4000) {
                levelup(PC);
            } else
                break;
        case 3:
            if (PC->experience >= 8000) {
                levelup(PC);
            } else
                break;
        case 4:
            if (PC->experience >= 16000) {
                levelup(PC);
            } else
                break;
        case 5:
            if (PC->experience >= 32000) {
                levelup(PC);
            } else
                break;
        case 6:
            if (PC->experience >= 64000) {
                levelup(PC);
            } else
                break;
        case 7:
            if (PC->experience >= 125000) {
                levelup(PC);
            } else
                break;
        case 8:
            if (PC->experience >= 250000) {
                levelup(PC);
            } else
                break;
        case 9:
            if (PC->experience >= 500000) {
                levelup(PC);
            } else
                break;
        default:
            break;
    }
}


TCharacter createCharacter() {
    TCharacter ch;
    TCharacter *Pch = &ch;
    rollAttributeScore(Pch);
    createAttributeLevelModifier(Pch);
    setAttributeModifier(Pch);
    setAttributeCheckBonus(Pch);
    setHitPoints(Pch);
    setInventory(Pch);
    return ch;
}


