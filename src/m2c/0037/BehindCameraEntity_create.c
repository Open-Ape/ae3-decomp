#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void Entity_construct_base();
void cameras_add();
M2C_UNK MessagePipe_construct();
void BehindCamera_construct();
extern M2C_UNK BehindCameraEntity_vtable;
extern M2C_UNK D_00715ED0;

M2C_UNK **BehindCameraEntity_create(M2C_UNK **arg0) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x40] __attribute__((aligned(16)));
    M2C_UNK **temp_v0;
    M2C_UNK **temp_v0_2;
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;

    var_s1 = arg0;
    temp_v0 = _Znwj(0xC0);
    var_s0 = temp_v0;
    Entity_construct_base(temp_v0, &D_00715ED0, 0xC0, var_s1, 5);
    M2C_FIELD(var_s0, _Bool *, 0xA0) = 0;
    M2C_FIELD(var_s0, s128 *, 0x60) = (s128) M2C_FIELD(var_s1, s128 *, 0);
    M2C_FIELD(var_s0, s32 *, 0xA4) = 0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &BehindCameraEntity_vtable;
    M2C_FIELD(var_s0, s128 *, 0x70) = (s128) M2C_FIELD(var_s1, s128 *, 0x10);
    M2C_FIELD(var_s0, s128 *, 0x80) = (s128) M2C_FIELD(var_s1, s128 *, 0x20);
    M2C_FIELD(var_s0, s128 *, 0x90) = (s128) M2C_FIELD(var_s1, s128 *, 0x30);
    MessagePipe_construct((u8 *)var_s0 + 0xAC);
    temp_v0_2 = _Znwj(0x120);
    var_s1 = temp_v0_2;
    M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(var_s0, s128 *, 0x60);
    M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(var_s0, s128 *, 0x70);
    BehindCamera_construct(temp_v0_2, (sp + 0x20));
    M2C_FIELD(var_s0, M2C_UNK ***, 0xA8) = var_s1;
    cameras_add(var_s1);
    return var_s0;
}
