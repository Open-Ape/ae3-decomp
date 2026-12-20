#include "common.h"

s32 func_00350970(void);
u8 func_0033A978(void *);
void func_0033A950(u8 **, u8);
void func_00332B90(void *);

void func_003268B0(u8 *self, s32 enabled)
{
    /* matching device: retain the original byte in s4 through all three calls. */
    register s32 show asm("s4");
    asm("andi %0,%1,0xff" : "=r"(show) : "r"(enabled));
    u8 mask[3];
    s32 i;

    if (func_00350970() == 0) {
        if (self[0x120] != 0) {
            mask[0] = 1;
            mask[1] = 0;
            mask[2] = 0;
        } else {
            mask[0] = 1;
            mask[1] = 1;
            mask[2] = 1;
        }
    } else {
        mask[0] = 1;
        mask[1] = 1;
        mask[2] = 0;
    }
    {
        void *parts[3] = { self + 0xB4, *(void **)(self + 4), self + 0x80 };
        for (i = 0; i < 3; i++) {
            void *part = parts[i];
            u8 on = mask[i] ? show != 0 : 0;

            if (func_0033A978(part) != on) {
                func_0033A950(part, on);
                func_00332B90(part);
            }
        }
    }
}
