#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
void Entity_construct_base(void *, void *, u32, void *, int);
void KeepWatchOnTrigger_construct();
extern s32 KeepWatchOnEntity_vtable;
extern s32 D_00719150;

void *KeepWatchOnEntity_create(void *arg0) {
    void *temp_v0;

    temp_v0 = _Znwj(0xC0);
    Entity_construct_base(temp_v0, &D_00719150, 0xC0, arg0, 5);
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &KeepWatchOnEntity_vtable;
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x80) = (s128) M2C_FIELD(arg0, s128 *, 0x20);
    M2C_FIELD(temp_v0, s128 *, 0x90) = (s128) M2C_FIELD(arg0, s128 *, 0x30);
    KeepWatchOnTrigger_construct(temp_v0 + 0xA0, 0, temp_v0);
    return temp_v0;
}
