#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
void *memmove(void *, const void *, u32);
extern void *playerDebug;

void playerDebug_deleteShapes(void) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 *current;
    /* matching device: retain the iterator in t7 at the loop head. */
    register s32 *var_t7 asm("t7");
    s32 temp_s0;
    s32 temp_s1;
    void *temp_s2;

    temp_s2 = playerDebug;
    var_t7 = M2C_FIELD(temp_s2, s32 **, 0xC);
loop_1:
    M2C_FIELD(sp, s32 **, 0x0) = var_t7;
    current = var_t7;
    if (current != M2C_FIELD(temp_s2, s32 **, 0x10)) {
        _ZdlPv((void *)*current);
        var_t7 = M2C_FIELD(sp, s32 **, 0x0) + 1;
        goto loop_1;
    }
    temp_s0 = M2C_FIELD(temp_s2, s32 *, 0xC);
    /* matching device: preserve the field read at this point. */
    temp_s1 = M2C_FIELD(temp_s2, volatile s32 *, 0x10);
    memmove((void *)temp_s0, (const void *)temp_s1, 0);
    M2C_FIELD(temp_s2, s32 *, 0x10) = (s32) (M2C_FIELD(temp_s2, s32 *, 0x10) - (((s32) (temp_s1 - temp_s0) >> 2) * 4));
}
