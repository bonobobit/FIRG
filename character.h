#ifndef FIRG_CHARACTER_H
#define FIRG_CHARACTER_H

#include <stdbool.h>

# define INV_SIZE 60
# define CH_MAX 10
enum Attributes {STR, DEX, CON, INT, WIS, CHA};
typedef struct Character {
    // Attributes
    int attributeScore[6];
    int primary[2];
    int attributeLevelModifier[6];
    int attributeModifier[6];
    int attributeCheckBonus[6];
    int hitPoints;
    int inventory[INV_SIZE];
    int standard_inventory;
    int encumbering_inventory;
    int unencumbering_inventory;
    int level;
    int arcane_spells_per_day;
    int used_arcane_spells;
    int divine_spells_per_day;
    int used_divine_spells;
} TCharacter;

const char *Attributes_name(enum Attributes);
int Attributes_value(char *);

void rollAttributeScore(TCharacter *);
void setAttributeLevelModifier(TCharacter *);
void setAttributeModifier(TCharacter *);
void setAttributeCheckBonus(TCharacter *);
bool attributeCheck(TCharacter *,char *, int);
void characterSheet(TCharacter *);
void setInventory(TCharacter *);
TCharacter createCharacter();

#endif //FIRG_CHARACTER_H
