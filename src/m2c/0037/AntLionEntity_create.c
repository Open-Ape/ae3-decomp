#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void Entity_construct_base(void *, const void *, s32, const void *, s32);
void EntityTransform_construct(void *);
void EntityTransform_constructFromName(void *, const void *, s32);
void Timer_set(f32 *, f32);
extern M2C_UNK AntLionEntity_vtable;
extern M2C_UNK D_00715870;

M2C_UNK **AntLionEntity_create(void *arg0) {
    u8 sp[0xB0] __attribute__((aligned(16)));
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    void *var_s1;

    var_s1 = arg0;
    temp_v0 = _Znwj(0x150);
    var_s0 = temp_v0;
    Entity_construct_base(temp_v0, &D_00715870, 0x150, var_s1 + 0x20, 5);
    M2C_FIELD(var_s0, s128 *, 0x60) = (s128) M2C_FIELD(var_s1, s128 *, 0);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &AntLionEntity_vtable;
    M2C_FIELD(var_s0, s128 *, 0x70) = (s128) M2C_FIELD(var_s1, s128 *, 0x10);
    M2C_FIELD(var_s0, s128 *, 0x80) = (s128) M2C_FIELD(var_s1, s128 *, 0x20);
    M2C_FIELD(var_s0, s128 *, 0x90) = (s128) M2C_FIELD(var_s1, s128 *, 0x30);
    M2C_FIELD(var_s0, s128 *, 0xA0) = (s128) M2C_FIELD(var_s1, s128 *, 0x40);
    M2C_FIELD(var_s0, s128 *, 0xB0) = (s128) M2C_FIELD(var_s1, s128 *, 0x50);
    M2C_FIELD(var_s0, s128 *, 0xC0) = (s128) M2C_FIELD(var_s1, s128 *, 0x60);
    EntityTransform_construct(var_s0 + 52);
    M2C_FIELD(var_s0, s32 *, 0x140) = 0;
    Timer_set((f32 *)(var_s0 + 81), 0.0f);
    M2C_FIELD(sp, s128 *, 0x90) = M2C_FIELD(var_s0, s128 *, 0xA0);
    M2C_FIELD(sp, s128 *, 0xA0) = M2C_FIELD(var_s0, s128 *, 0xB0);
    EntityTransform_constructFromName(sp, (sp + 0x90), 1);
    M2C_FIELD(var_s0, s128 *, 0xD0) = M2C_FIELD(sp, s128 *, 0x0);
    M2C_FIELD(var_s0, s128 *, 0xE0) = M2C_FIELD(sp, s128 *, 0x10);
    M2C_FIELD(var_s0, s128 *, 0xF0) = M2C_FIELD(sp, s128 *, 0x20);
    M2C_FIELD(var_s0, s128 *, 0x100) = M2C_FIELD(sp, s128 *, 0x30);
    M2C_FIELD(var_s0, s128 *, 0x110) = M2C_FIELD(sp, s128 *, 0x40);
    M2C_FIELD(var_s0, s128 *, 0x120) = M2C_FIELD(sp, s128 *, 0x50);
    M2C_FIELD(var_s0, s128 *, 0x130) = M2C_FIELD(sp, s128 *, 0x60);
    return var_s0;
}
