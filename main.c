#include <stdlib.h>
#include <time.h>
#include "character.h"

int main(void) {
    srand(time(NULL));
    TCharacter character[CH_MAX];
    character[0] = createCharacter();
    character[1] = createCharacter();

    characterSheet(&character[0]);
    attributeCheck(&character[0], "STR", 15);
    characterSheet(&character[1]);
    attributeCheck(&character[1], "DEX", 15);
    earnExperience(&character[0], 100000);

    return 0;
}