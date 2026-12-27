#include "common.h"
#include "m2c_macros.h"

s128 Zenmai_getPosition();
M2C_UNK dropItems();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Drops items at the wind-up key's position when the key is lost. */
void enemy_Butanko_KeyGoneListener_onKeyGone(s32 arg0, s32 arg1) {
    s128 sp;
    sp = Zenmai_getPosition(arg1);
    dropItems(&sp, 0, 0x64, 0);
}
