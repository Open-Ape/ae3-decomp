#include "common.h"
#include "m2c_macros.h"
void func_0023C3D8();
void func_0023C898(s32, f32);
f32 func_0023CAE8();
void func_0035C44C();
M2C_UNK func_003622A8();
s32 func_0036252C(M2C_UNK *, s128, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32);
f32 func_0036721C();
s32 func_003704E8();
s32 func_0037052C();
void EntityStateMachine_update();
void Timer_advance(void *, f32);
void * func_00384388();
f32 func_003843F8();
extern f32 D_00635488;
extern s32 D_006981A8;
extern s32 D_00699A00;
extern M2C_UNK D_0071BFB8;
extern M2C_UNK D_0071BFD0;
extern M2C_UNK D_0071BFE8;
extern M2C_UNK D_0071C000;
extern M2C_UNK D_0071C010;
extern M2C_UNK D_0071C020;
extern M2C_UNK D_0071C030;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void RollerHandleEntity_update(void *arg0) {
    u8 sp[0x50] __attribute__((aligned(16)));
    f32 *threshold;
    f32 *var_t7;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 limit;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f21;
    f32 fraction;
    /* matching device: keep the previous fraction live through the threshold loop. */
    register f32 previous asm("$f3");
    f32 var_f0;
    /* matching device: retain the two threshold operands. */
    register f32 lower asm("$f0");
    register f32 upper asm("$f1");
    f32 offset;
    /* matching device: keep the sound position across the name lookup. */
    register s128 soundPosition asm("s0");
    s32 temp_s3;
    s32 temp_t7;
    s32 handle;
    s32 index;
    s32 count;

    EntityStateMachine_update(M2C_FIELD(arg0, s32 *, 0x58));
    Timer_advance(arg0 + 0x180, 1.0f);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x4F4);
    if (temp_t7 > 0) {
        M2C_FIELD(arg0, s32 *, 0x4F4) = (s32) (temp_t7 - 1);
    }
    temp_s3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x74), s32 *, 0xFC);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) - (M2C_FIELD(arg0, f32 *, 0x188) * D_00635488));
    temp_f0 = func_003843F8(D_00699A00, &D_0071BFB8);
    if (M2C_FIELD(arg0, f32 *, 0x104) < temp_f0) {
        M2C_FIELD(arg0, f32 *, 0x104) = temp_f0;
    }
    temp_f0_2 = func_003843F8(D_00699A00, &D_0071BFD0) * D_00635488;
    if (temp_f0_2 < M2C_FIELD(arg0, f32 *, 0x104)) {
        M2C_FIELD(arg0, f32 *, 0x104) = temp_f0_2;
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x4F0);
    temp_f21 = M2C_FIELD(arg0, f32 *, 0x100);
    if (temp_f1 > 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x4F0) = (f32) (temp_f1 - D_00635488);
        temp_f0_3 = func_003843F8(D_00699A00, &D_0071BFE8) * D_00635488 * M2C_FIELD(arg0, f32 *, 0x4F0);
        var_t7 = (f32 *)(sp + 0x40);
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x104) * D_00635488;
        M2C_FIELD(sp, f32 *, 0x40) = temp_f1_2;
        M2C_FIELD(sp, f32 *, 0x44) = temp_f0_3;
        if (!(temp_f0_3 <= temp_f1_2)) {
            var_t7 = (f32 *)(sp + 0x44);
        }
        var_f0 = M2C_FIELD(arg0, f32 *, 0x100) + *var_t7;
    } else {
        var_f0 = temp_f21 + (M2C_FIELD(arg0, f32 *, 0x104) * D_00635488);
    }
    M2C_FIELD(arg0, f32 *, 0x100) = var_f0;
    temp_f0_4 = func_003843F8(D_00699A00, &D_0071C000);
    if (temp_f0_4 < M2C_FIELD(arg0, f32 *, 0x100)) {
        M2C_FIELD(arg0, f32 *, 0x100) = temp_f0_4;
        M2C_FIELD(arg0, f32 *, 0x104) = 0.0f;
        (*M2C_FIELD(arg0, void (***)(void *, M2C_UNK), 0x5C))(arg0 + 0x5C, 1);
    }
    if (M2C_FIELD(arg0, f32 *, 0x100) < 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x100) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) * -0.33f);
    }
    if (M2C_FIELD(arg0, s32 *, 0x4F4) > 0) {
        M2C_FIELD(arg0, f32 *, 0x100) = temp_f21;
    }
    previous = M2C_FIELD(arg0, f32 *, 0x6C);
    /* matching device: load the previous fraction before the division. */
    __asm__("" : "+f"(previous));
    fraction = M2C_FIELD(arg0, f32 *, 0x100) / temp_f0_4;
    M2C_FIELD(arg0, f32 *, 0x6C) = EE_fminn(EE_fmaxx(fraction, 0.0f), 1.0f);
    offset = 0.01f;
    if (!((fraction - previous) > 0.0f)) {
        offset = -0.01f;
    }
    if (previous != fraction) {
        index = 0;
        if (M2C_FIELD(arg0, s32 *, 0x500) == 0) {
            count = 1;
            upper = fraction + offset;
            lower = fraction - offset;
            goto block_21;
        }
        threshold = arg0 + 0x4F8;
loop_24:
        limit = *threshold;
        threshold++;
        if (((limit - previous) * (limit - fraction)) < 0.0f) {
            if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x504)) & 0xFF) {
                func_003622A8(M2C_FIELD(arg0, s32 *, 0x504), 1);
            }
            soundPosition = M2C_FIELD(arg0, s128 *, 0x30);
            /* matching device: preserve the full position across the call. */
            __asm__("" : "+r"(soundPosition));
            func_00384388((sp + 0x20), D_00699A00, &D_0071C010);
            /* matching device: stage the sound arguments across the vector transfer. */
            register M2C_UNK *id asm("a0") = (M2C_UNK *)(sp + 0x20);
            register int left asm("a2") = 0x40;
            register s128 position asm("a1") = soundPosition;
            register f32 volume asm("$f12") = 1.0f;
            __asm__("" : : "r"(id), "r"(left), "r"(position), "f"(volume));
            handle = func_0036252C(id, position, left, 0x40, 0, 0, 0, volume);
            M2C_FIELD(arg0, s32 *, 0x504) = handle;
            if (func_0037052C(handle) & 0xFF) {
                temp_f20 = func_0036721C(D_006981A8, &D_0071C020);
                temp_f20_2 = temp_f20 + (fraction * func_0036721C(D_006981A8, &D_0071C030));
                func_0035C44C(func_003704E8(M2C_FIELD(arg0, s32 *, 0x504)), (s32) temp_f20_2);
            }
            count = M2C_FIELD(arg0, s32 *, 0x500) + 1;
            upper = fraction + offset;
            lower = fraction - offset;
block_21:
            M2C_FIELD(arg0, s32 *, 0x500) = count;
            M2C_FIELD(arg0, f32 *, 0x4FC) = lower;
            M2C_FIELD(arg0, f32 *, 0x4F8) = upper;
        } else {
            index += 1;
            if (index < 2) {
                goto loop_24;
            }
        }
    }
    func_0023C3D8(temp_s3, arg0 + 0x80);
    func_0023C898(temp_s3, M2C_FIELD(arg0, f32 *, 0xE0));
    temp_f20_3 = M2C_FIELD(arg0, f32 *, 0xE0) + D_00635488;
    M2C_FIELD(arg0, f32 *, 0xE0) = EE_fminn(temp_f20_3, func_0023CAE8(temp_s3, 0));
}
