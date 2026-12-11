#include "dice.h"
#include <stdlib.h>

#include "character.h"

int roll(int rolls, int die) {
    int sum = 0;
    for (int i = 0; i < rolls; i++) {
        sum += (rand() % die) +1;
    }
    return sum;
}

void hitDice(TCharacter *PC) {
    if ((PC->primary[0] == CON) || (PC->primary[1] == CON)) {
        PC->hitPoints += (roll(1,8) + PC->attributeModifier[CON]);
    } else {
        PC->hitPoints += (roll(1,6) + PC->attributeModifier[CON]);
    }
}