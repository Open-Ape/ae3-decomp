/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_001E0D74(void *, const char *, ...);
typedef struct SHandle SHandle;
SHandle *func_001E11E8(const char *);
int func_0032D214(void);
void Octaword_fromText(void *, const void *);
s32 func_003704E8(s32);
void EntityState_construct_base(void *, void *);
void func_003781D0(void *, void *);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
s32 func_0037C7A0(s32);
extern M2C_UNK State_waiting_for_inrange_vtable;
extern M2C_UNK State_included_vtable;
extern M2C_UNK D_0071B1A8;
extern M2C_UNK D_0071B2C0;
extern s128 D_0071B9C0;
extern M2C_UNK D_0071B9D0;
extern M2C_UNK D_0071B9E0;

typedef float Vec __attribute__((vector_size(16)));
void State_including_for_inrange_onUpdate(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    M2C_UNK **var_s0;
    f32 temp_f1;
    s32 var_v0;
    s32 var_v0_2;
    void **temp_v0;
    void **temp_v0_2;
    void *temp_a0;
    void *var_s1;

    var_s0 = arg0 + 0x58;
    var_s1 = arg0;
    Timer_advance((f32 *)var_s0, 1.0f);
    temp_a0 = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x14), void **, 0x14);
    Timer_advance(temp_a0 + 0x650, M2C_FIELD(temp_a0, f32 *, 0x160) * 3.0f);
    temp_f1 = M2C_FIELD(var_s1, f32 *, 0x54) + 0.02f;
    M2C_FIELD(var_s1, f32 *, 0x54) = temp_f1;
    Timer_advance(var_s1 + 0x50, temp_f1);
    temp_v0 = (void **)func_0032D214();
    if (temp_v0 != NULL) {
        var_v0 = M2C_FIELD(*temp_v0, s32 (**)(void **, s128), 8)(temp_v0, D_0071B9C0);
    } else {
        var_v0 = 0;
    }
    if (var_v0 != 0) {
        temp_v0_2 = (void **)func_0032D214();
        if (temp_v0_2 != NULL) {
            var_v0_2 = M2C_FIELD(*temp_v0_2, s32 (**)(void **, s128), 8)(temp_v0_2, D_0071B9C0);
        } else {
            var_v0_2 = 0;
        }
        if (func_0037C7A0(var_v0_2) != 0) {
            var_s0 = _Znwj(0x60);
            Octaword_fromText(sp, &D_0071B9D0);
            EntityState_construct_base(var_s0, sp);
            *var_s0 = &State_included_vtable;
            Timer_set((f32 *)((u8 *)var_s0 + 0x40), 0.0f);
            /* matching device: read the constant vector in vf0. */
            register Vec unit asm("vf0");
            M2C_FIELD(var_s0, Vec *, 0x50) = unit;
            func_001E0D74((void *)func_003704E8((s32)func_001E11E8((const char *)&D_0071B2C0)), (const char *)&D_0071B9E0);
            goto block_7;
        }
        if (Timer_get((f32 *)var_s0) > 3.0f) {
            goto block_10;
        }
    } else {
block_10:
        var_s0 = _Znwj(0x50);
        Octaword_fromText(sp, &D_0071B1A8);
        EntityState_construct_base(var_s0, sp);
        M2C_FIELD(var_s0, M2C_UNK **, 0) = &State_waiting_for_inrange_vtable;
        Timer_set((f32 *)((u8 *)var_s0 + 0x44), 0.0f);
        M2C_FIELD(var_s0, s8 *, 0x40) = 0;
block_7:
        func_003781D0(var_s1, var_s0);
    }
}
