#include "common.h"

/* The Japanese version has this code inside func_001E53D8 and no separate function. */
#ifndef VERSION_SCPS_15096
struct Target { u8 pad[0x25]; bool flag; };
struct Self { u8 pad[0x18]; u8 *target; };

extern "C" {
void *_Znwj(u32);
void func_001F0430(void *, s32);
void func_001F04BC(void *, u32);
s32 func_001DFE0C(s32);
void func_004CBD84(void *, void **);
}

extern "C" void func_001E59AC(Self *self, s32 mode)
{
    void *obj = _Znwj(0x14);
    func_001F0430(obj, 4);
    void *ref = obj;
    if (mode == 0) {
        ((Target *)self->target)->flag = 0;
    } else {
        ((Target *)self->target)->flag = 1;
    }
    /* matching device: constrain the lifetime of mode. */
    __asm__("" : "+r"(mode));
    u32 c = func_001DFE0C(mode);
    u32 v = 0xFF00FF00;
    v &= c;
    v |= ((c & 0xFF) << 16) + ((c >> 16) & 0xFF);
    func_001F04BC(ref, v | 0x80000000);
    func_004CBD84(self->target + 0xD0, &ref);
    func_004CBD84(self->target + 0x74, &ref);
}
#endif
