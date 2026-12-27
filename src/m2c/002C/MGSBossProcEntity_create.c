#include "common.h"
#include "m2c_macros.h"
void *_Znwj(M2C_UNK);
void Entity_construct_base(void *, void *, u32, int, int);
void MGSBossCamera_construct();
extern s32 MGSBossProcEntity_vtable;
extern s32 D_006F9B38;

void *MGSBossProcEntity_create(s32 arg0, void *arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = _Znwj(0xC0);
    Entity_construct_base(temp_v0, &D_006F9B38, 0xC0, arg0, 4);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &MGSBossProcEntity_vtable;
    MGSBossCamera_construct(temp_v0 + 0x80);
    M2C_FIELD(temp_v0, s32 *, 0xB0) = arg2;
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, s32 *, 0xBC) = 0x80000000;
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    return temp_v0;
}
