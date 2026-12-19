#include "common.h"

typedef struct {
    s32 state;
    s32 bank;
    u8 pad08[0x374];
    s32 total;
    s32 count;
} Slot;

void *func_00252E1C(void);
s32 func_00252D94(void *, s32);
void func_00252D74(void *, s32, s32, s32, s32);
Slot *func_003F7018(s32);
void func_0035E094(Slot *);

s32 func_0035E27C(s32 id, s32 event, s32 arg2, s32 arg3)
{
    void *banks = func_00252E1C();
    Slot *s = func_003F7018(id);

    switch (event) {
    case 1:
        if (!func_00252D94(banks, s->bank))
            return -2;
        func_00252D74(banks, s->bank, arg2, arg3, 1);
        if (++s->count >= 4)
            s->total += arg3;
        break;
    case 4:
        if (s->state == 12) {
            s->state = 3;
            break;
        }
        func_0035E094(s);
        break;
    case 8:
        if (func_00252D94(banks, s->bank))
            return 0;
        return -2;
    case 16:
        if (func_00252D94(banks, s->bank)) {
            s->state = 8;
            return 0;
        }
        return -2;
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
    return 0;
}
