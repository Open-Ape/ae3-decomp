#include "m2c_ee_packed.h"

/* Remembers the height at which the object stands before the roller handle lifts it. */
void State_rollertrans_onFirstUpdate(char *obj) {
    s128 v = *(s128 *)(*(char **)(obj + 0x14) + 0x660);
    v = m2c_ee_prot3w(v);
    int y;
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(v));
    *(int *)(obj + 0x40) = y;
}

/* Keeps the start height of the object as in State_rollertrans, although this state does not use it. */
void State_rolleranim_onFirstUpdate(char *obj) {
    s128 v = *(s128 *)(*(char **)(obj + 0x14) + 0x660);
    v = m2c_ee_prot3w(v);
    int y;
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(v));
    *(int *)(obj + 0x40) = y;
}
