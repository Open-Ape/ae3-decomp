/* matching device: -fforce-addr preserves the loop address calculation. */
#include "common.h"
#include "m2c_macros.h"

s32 func_0015DCDC(s32 ***, s32);
s32 func_0015DCF4(void **);
void func_0049BE54(void *, u32, const s32 *);

void func_0049BCDC(void *arg0, s32 ***arg1) {
    /* matching device: retain the stack slot before the resize argument. */
    u8 pad[16];
    s32 initial;
    s32 (***item)(void *);
    s32 *slot;
    s32 current;
    s32 count;
    s32 index;

    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    count = func_0015DCF4((void **)arg1);
    initial = 0;
    func_0049BE54(arg0, count, &initial);
    if (count > 0) {
        index = 0;
        /* matching device: constrain the lifetime of index. */
        while (0) {}
        do {
            current = index;
            slot = M2C_FIELD(arg0, s32 **, 0) + index;
            index += 1;
            item = (s32 (***)(void *))func_0015DCDC(arg1, current);
            *slot = (**item)(item);
        } while (index < count);
    }
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, _Bool *, 0x30) = 1;
    M2C_FIELD(arg0, _Bool *, 0x31) = 0;
}
