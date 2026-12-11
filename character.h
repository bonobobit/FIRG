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
    int experience;
    int arcane_spells_per_day;
    int used_arcane_spells;
    int divine_spells_per_day;
    int used_divine_spells;
} TCharacter;

const char *Attributes_name(enum Attributes);
int Attributes_value(char *);

// funcs with "set" are used for both creating and updating
// funcs with either "create" or "update" are used at character creation and at level-up respectively
void rollAttributeScore(TCharacter *);
void createAttributeLevelModifier(TCharacter *);
void updateAttributeLevelModifier(TCharacter *);
void setAttributeModifier(TCharacter *);
void setAttributeCheckBonus(TCharacter *);
bool attributeCheck(TCharacter *,char *, int); //change to performAttributeCheck ?
void characterSheet(TCharacter *);
void setInventory(TCharacter *);
void earnExperience(TCharacter *, int);
TCharacter createCharacter();

#endif //FIRG_CHARACTER_H
