#include "common.h"
#include "m2c_macros.h"
void *getMotionTable(void);
void *MotionTable_getName(void *, unsigned);
void Puppet_show();
void Puppet_applyMotions(void *);
s32 Puppet_setMotion(void *, void *, s32, s32, f32);
f32 Puppet_getMotionLength(void *, s32, s32);
void Puppet_update();

void ConteLauncherEntity_update(void *input) {
    /* matching device: keep the incoming object in s0 outside the indexed loop. */
    register void *arg0 asm("s0") = input;
    s32 temp_s0;
    s32 temp_t6;
    s32 temp_t7;
    s32 temp_t7_2;
    s32 temp_t7_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s3;
    /* matching device: pin the final loop index to t4. */
    register s32 var_t4 asm("t4");
    s32 var_t6;
    void *temp_s1;

    if ((M2C_FIELD(arg0, u8 *, 0x65) != 0) && (M2C_FIELD(arg0, s32 *, 0x5B4) > 0)) {
        var_s1 = 0;
        do {
            temp_t7 = var_s1 * 4;
            var_s1 += 1;
            Puppet_update(*(s32 *)(temp_t7 + M2C_FIELD(arg0, s32 *, 0x5B8)));
        } while (var_s1 < M2C_FIELD(arg0, s32 *, 0x5B4));
    }
    if (M2C_FIELD(arg0, s32 *, 0x5B4) > 0) {
        var_s1_2 = 0;
        do {
            temp_t7_2 = var_s1_2 * 4;
            var_s1_2 += 1;
            Puppet_show(*(s32 *)(temp_t7_2 + M2C_FIELD(arg0, s32 *, 0x5B8)), 0);
        } while (var_s1_2 < M2C_FIELD(arg0, s32 *, 0x5B4));
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x60), void (**)(void *), 0xC)(arg0 + 0x60);
    var_t6 = M2C_FIELD(arg0, s32 *, 0x7C);
    if (var_t6 == 4) {
        if (M2C_FIELD(arg0, s32 *, 0x5B4) > 0) {
            /* matching device: free s0 for the array offset while s2 holds the owner. */
            register void *owner asm("s2") = arg0;
            var_s3 = 0;
            do {
                temp_s0 = var_s3 * 4;
                var_s3 += 1;
                if (*(s32 *)(temp_s0 + M2C_FIELD(owner, s32 *, 0x5BC)) >= 0) {
                    temp_s1 = *(void **)(temp_s0 + M2C_FIELD(owner, s32 *, 0x5B8));
                    M2C_FIELD(temp_s1, _Bool *, 0x121) = 1;
                    if (Puppet_setMotion(temp_s1, MotionTable_getName(getMotionTable(), *(s32 *)(temp_s0 + M2C_FIELD(owner, s32 *, 0x5BC))), 0, 0, 0) != 0) {
                        Puppet_applyMotions(temp_s1);
                    }
                    Puppet_getMotionLength(temp_s1, 0, 0);
                }
            } while (var_s3 < M2C_FIELD(owner, s32 *, 0x5B4));
            arg0 = owner;
            /* matching device: read the mode only after restoring the original owner register. */
            __asm__("" : "+r"(arg0));
            var_t6 = M2C_FIELD(arg0, s32 *, 0x7C);
        }
    }
    if (var_t6 == 6) {
        temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x5B4);
        if (temp_t7_3 > 0) {
            var_t4 = 0;
            /* matching device: materialize zero in the pinned index register. */
            __asm__("" : "+r"(var_t4));
            do {
                temp_t6 = var_t4 * 4;
                var_t4 += 1;
                if (*(s32 *)(temp_t6 + M2C_FIELD(arg0, s32 *, 0x5BC)) >= 0) {
                    M2C_FIELD(*(s32 *)(temp_t6 + M2C_FIELD(arg0, s32 *, 0x5B8)), s8 *, 0x11D) = 1;
                }
            } while (var_t4 < temp_t7_3);
        }
    }
    M2C_FIELD(arg0, u8 *, 0x2B8) = (u8) M2C_FIELD(arg0, u8 *, 0x65);
}
