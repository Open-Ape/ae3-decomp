#include "common.h"

void dropItems(s128 *, s32, s32, s32);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s128 Zenmai_getPosition();

/* When the detached windup key disappears, drops items at its last position. */
void GroundEnemy_KeyGoneListener_onKeyGone(s32 arg0, s128 *arg1) {
    s128 sp0;

    sp0 = Zenmai_getPosition(arg1);
    dropItems(&sp0, 0, 0x64, 0);
}
