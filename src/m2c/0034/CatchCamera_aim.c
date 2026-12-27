#include "common.h"
#include "m2c_macros.h"
M2C_UNK CatchAction_aimAtSpecter();
f32 catching_angleOfZX(f32, f32);
void ** AimTarget_getEntity(void *arg0);
extern s32 D_00712D0C;
extern s32 D_00712D14;
extern s32 D_00712D1C;
extern s32 CatchAction_stepUpdateSuccess(void *);
extern s32 CatchAction_stepUpdateFailure(void *);
extern s32 CatchAction_stepUpdateRelease(void *);

/* matching device: low vector word extraction. */
static inline s32 LowWord(s128 x) { s32 w; __asm__("sll %0,%1,0":"=r"(w):"r"(x)); return w; }

/* Applies the current catch action's camera settings during success, release or failure while its target is still
 * present. */
void CatchCamera_aim(void *arg0, void *arg1) {
    f32 temp_f0;
    s32 temp_t5;
    s32 temp_t5_2;
    s32 var_t4;
    void *temp_a0;
    void *temp_s2;
    void *temp_t6;

    temp_t6 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void **, 0x20), void **, 0x40C);
    if ((M2C_FIELD(temp_t6, s32 *, 8) != 0) && (AimTarget_getEntity(*(void **)((M2C_FIELD(temp_t6, s32 *, 0x1C) * 4) + M2C_FIELD(temp_t6, s32 *, 4))) != 0)) {
        temp_a0 = M2C_FIELD(arg0, void **, 0xC);
        M2C_FIELD(arg1, f32 *, 0x204) = 0;
        temp_s2 = arg1 + 0x204;
        /* matching device: preserve the field read at this point. */
        temp_t5 = M2C_FIELD(temp_a0, volatile s32 *, 0x140);
        var_t4 = 0;
        M2C_FIELD(arg1, f32 *, 0x208) = 0.3f;

        M2C_FIELD(arg1, f32 *, 0x20C) = 0.3f;
        if (temp_t5 == (s32)&CatchAction_stepUpdateSuccess) {
            if ((M2C_FIELD(temp_a0, s32 *, 0x144) == D_00712D0C) || (temp_t5 == 0)) {
                M2C_FIELD(M2C_FIELD(temp_a0, void **, 0), void (**)(void *, void *), 0x2C)(temp_a0, arg1);
                CatchAction_aimAtSpecter(M2C_FIELD(arg0, void **, 0xC), arg1);
                goto block_6;
            }
        }
        temp_t5_2 = M2C_FIELD(temp_a0, s32 *, 0x140);
        if ((temp_t5_2 == (s32)&CatchAction_stepUpdateRelease) && ((M2C_FIELD(temp_a0, s32 *, 0x144) == D_00712D14) || (temp_t5_2 == 0))) {
            typedef long long v2di __attribute__((vector_size(16)));
            union { s32 bits; f32 f; } hi, lo;
            s128 value = M2C_FIELD(temp_a0, s128 *, 0x40);
            lo.bits = LowWord(value);
            hi.bits = LowWord((s128)__builtin_mips5900_pcpyud((v2di)value, (v2di)(s128)0));
            temp_f0 = catching_angleOfZX(hi.f, lo.f);
            M2C_FIELD(arg1, f32 *, 0x190) = temp_f0;
            M2C_FIELD(arg1, f32 *, 0x198) = temp_f0;
            M2C_FIELD(arg1, f32 *, 0x194) = temp_f0;
            M2C_FIELD(arg1, s32 *, 0x184) = 0;
            M2C_FIELD(arg1, s32 *, 0x180) = 0;
            temp_a0 = M2C_FIELD(arg0, void **, 0xC);
            M2C_FIELD(M2C_FIELD(temp_a0, void **, 0), void (**)(void *, void *), 0x38)(temp_a0, arg1);
            goto block_6;
        }
        if ((temp_t5_2 == (s32)&CatchAction_stepUpdateFailure) && ((M2C_FIELD(temp_a0, s32 *, 0x144) == D_00712D1C) || (temp_t5_2 == 0))) {
            M2C_FIELD(M2C_FIELD(temp_a0, void **, 0), void (**)(void *, void *), 0x44)(temp_a0, arg1);

block_6:
            var_t4 = 1;
        }
        if (var_t4 != 0) {
            M2C_FIELD(temp_s2, s32 *, 0x18) = (s32) (M2C_FIELD(temp_s2, s32 *, 0x18) & ~0x2DB);
        }
    }
}
