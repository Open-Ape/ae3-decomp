#include "common.h"

s128 *operator_new();
void OrderSequence_construct(void *, s32);

/* Makes the order that runs up to 32 other orders one after another, a given number of times or endlessly with a count
 * of -1. */
void *OrderSequence_create(s32 arg0) {
    void *p = operator_new(0xD0);
    OrderSequence_construct(p, arg0);
    return p;
}
