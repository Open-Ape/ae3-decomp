/* matching device: folder uses -fno-schedule-insns for instruction scheduling. */
#include "common.h"
#include "m2c_macros.h"
int getTrapSingle();
extern s128 D_007194C0; /* "iDashBallHolder" */

static inline void *load_pointer(void **p) { return *p; }

/* Collects the positions of all dash balls of the stage in one array and returns it, or 0 without the holder; nobody
 * calls it. */
void *trapSingle_getDashBallPositions(void) {
    s32 temp_t4;
    u32 var_t3;
    void **temp_v0;
    void **temp_v0_2;
    void *temp_t5;
    void *temp_t6;
    void *temp_t7;
    void *var_v0;

    temp_v0 = (void **)getTrapSingle();
    temp_v0_2 = M2C_FIELD(load_pointer(temp_v0), void **(**)(void **, s128), 8)(temp_v0, D_007194C0);
    var_t3 = 0;
    if (temp_v0_2 == NULL) {
        var_v0 = NULL;
        /* matching device: extend the lifetime of var_v0 across adjacent operations. */
        __asm__ volatile("" : "+r"(var_v0));
    } else {
loop_3:
        temp_t5 = load_pointer(temp_v0_2);
        s32 end = (s32)M2C_FIELD(temp_t5, s32 *, 0x94);
        temp_t4 = M2C_FIELD(temp_t5, s32 *, 0x90);
        var_v0 = temp_t5 + 0xA0;
        if (var_t3 < (u32) ((s32) (end - temp_t4) >> 2)) {
            temp_t6 = temp_t5 + (var_t3 * 0x10);
            temp_t7 = load_pointer((void **)((u8 *)temp_t4 + var_t3 * 4));
            var_t3 += 1;
            M2C_FIELD(temp_t6, s128 *, 0xA0) = (s128) M2C_FIELD(temp_t7, s128 *, 0x30);
            goto loop_3;
        }
    }
    return var_v0;
}
