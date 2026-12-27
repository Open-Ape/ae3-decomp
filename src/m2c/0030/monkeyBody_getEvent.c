#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 monkeyEvent_chooseKind(u8, s32, f32);
void *monkeyEvents_find(s32, s32, s32);
s32 senses_seesEnemy(s32);

void *monkeyBody_getEvent(void *arg0) {
    s32 temp_s1;

    temp_s1 = monkeyEvent_chooseKind(M2C_FIELD(arg0, u8 *, 0x50), M2C_FIELD(arg0, s32 *, 0x34), M2C_FIELD(arg0, f32 *, 0x4C));
    return monkeyEvents_find(M2C_FIELD(arg0, s32 *, 0x24), senses_seesEnemy(M2C_FIELD(arg0, s32 *, 0x20)), temp_s1);
}
