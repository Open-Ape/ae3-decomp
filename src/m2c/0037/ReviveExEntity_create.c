#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
void Entity_construct_base(void *, void *, u32, void *, int);
s32 IfcReviveEx_construct();
extern s32 ReviveExEntity_vtable;
extern s32 D_007182C0;

void *ReviveExEntity_create(void *arg0) {
    void *temp_v0;

    temp_v0 = _Znwj(0xB0);
    Entity_construct_base(temp_v0, &D_007182C0, 0xB0, arg0 + 0x20, 5);
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &ReviveExEntity_vtable;
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x80) = (s128) M2C_FIELD(arg0, s128 *, 0x20);
    M2C_FIELD(temp_v0, s128 *, 0x90) = (s128) M2C_FIELD(arg0, s128 *, 0x30);
    IfcReviveEx_construct(temp_v0 + 0xA0, temp_v0);
    M2C_FIELD(temp_v0, s32 *, 0xA4) = 0;
    M2C_FIELD(temp_v0, s32 *, 0xA8) = 0;
    return temp_v0;
}
