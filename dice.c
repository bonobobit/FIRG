#include "dice.h"
#include <stdlib.h>

int roll(int rolls, int die) {
    int sum = 0;
    for (int i = 0; i < rolls; i++) {
        sum += (rand() % die) +1;
    }
    return sum;
}