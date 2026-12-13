#include "common.h"

typedef struct { int pad; s128 *items; } Slots;

s128 func_0021B180(Slots *slots, unsigned i) {
    return slots->items[i];
}

void func_0021B240(Slots *slots, unsigned i, s128 value) {
    slots->items[i] = value;
}
