#include "common.h"

#define F(p, o, T) (*(T *)((u8 *)(p) + (o)))

extern "C" void VInterpolate_onFirstUpdate(u8 *self)
{
    u8 *o = F(self, 0x14, u8 *);
    u8 *d = F(o, 0x46C, u8 *);
    u8 *s = F(o, 0x3E0, u8 *);
    u128 sa = F(s, 0x0, u128);
    u128 sc = F(s, 0x20, u128);
    u128 db = F(d, 0x10, u128);
    u128 dc = F(d, 0x20, u128);
    F(d, 0x30, u128) = db;
    F(d, 0x40, u128) = dc;
    F(d, 0x50, u128) = sa;
    F(d, 0x60, u128) = sc;
    asm volatile("" ::: "memory"); /* matching device: barrier */
    F(d, 0x70, s32) = 0;
}
