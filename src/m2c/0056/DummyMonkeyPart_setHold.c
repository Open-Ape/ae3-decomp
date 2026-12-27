#include "common.h"
#include "m2c_macros.h"

s32 (***getPlayer())(M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 (***monkeyProcess_createTurn(void *, M2C_UNK, M2C_UNK))(M2C_UNK);
s32 (***monkeyProcess_createNormal(void *, s32, s32, M2C_UNK))(M2C_UNK);
s32 (***monkeyProcess_update(s32 (***)(M2C_UNK), M2C_UNK *, s32, s32, s32, s32))(M2C_UNK);
s32 (***operator_new(M2C_UNK))(M2C_UNK);
extern s32 (*monkey_KnockProcess_vtable)(M2C_UNK **);
extern s32 (*monkey_FlyingMoveProcess_vtable)(M2C_UNK **);

typedef struct { s128 m[4]; } Mat;
void DummyMonkeyPart_setHold(void *arg0, s32 arg1, Mat *arg2) {
    s128 t = arg2->m[0];
    M2C_FIELD(arg0, s8 *, 0x50) = 1;
    M2C_FIELD(arg0, s128 *, 0x10) = t;
    M2C_FIELD(arg0, s128 *, 0x20) = arg2->m[1];
    M2C_FIELD(arg0, s128 *, 0x30) = arg2->m[2];
    M2C_FIELD(arg0, s128 *, 0x40) = arg2->m[3];
}
