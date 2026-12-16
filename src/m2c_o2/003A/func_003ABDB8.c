#include "common.h"

typedef struct { u8 pad[0x10]; u16 flags; } Header;

void func_003ABBD0(void *, u8 *, u8 *, Header *, u32);
void func_003ABAA8(u8 *, u8 *, Header *);

void func_003ABDB8(void *arg, u8 *out, u8 *input, Header *h, u32 flags)
{
    func_003ABBD0(arg, out, input, h, flags);
    if (flags & 0x222) {
        s32 mode = (h->flags & 2) != 0;
        func_003ABAA8(out + 0x30, mode ? input + 8 : input + 12, h);
        func_003ABAA8(out + 0x60, mode ? input + 4 : input + 6, h);
    }
}
