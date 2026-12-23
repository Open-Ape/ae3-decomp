/* matching device: -fno-builtin keeps the packet copy as a call to memcpy. */
#include "common.h"

s64 func_00283F24(void);
s64 func_00283F34(void);
s64 func_00283F44(void);
void func_0028A890(u64 *, u64, u64, u64);
u64 *func_003AFDD8(u64 *, u16, u8, s64);
void *memcpy(void *, const void *, u32);
extern s32 D_00649DC4;

u64 *func_0028A8E8(void *self, u64 *out, s32 mode)
{
    u64 packet[6] __attribute__((aligned(16)));
    s64 base;
    s32 height = D_00649DC4;

    switch (mode) {
    case 0x800:
    default:
        base = func_00283F34();
        break;
    case 0x802:
        base = func_00283F44();
        break;
    case 0x801:
        base = func_00283F24();
        break;
    }
    {
        /* matching device: hold the argument in a1 for the call. */
        register s64 passArg asm("a1") = base;
        __asm__("" : : "r"(passArg));
        func_0028A890(packet, passArg, 512, height);
    }

    out = func_003AFDD8(out, 4, 16, 0);
    u64 *head = out;
    out = head + 2;
    u64 *end = out + 6;
    /* matching device: advance the cursor independently of the copy destination. */
    asm("" : "+r"(end));
    head[0] = (1ULL << 60) | 0x8003;
    head[1] = 14;
    memcpy(out, packet, sizeof(packet));
    return end;
}
