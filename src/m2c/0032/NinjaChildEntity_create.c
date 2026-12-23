#include "common.h"

typedef long long v2di __attribute__((vector_size(16)));
void *_Znwj(u32);
s8 NinjaChildEntity_construct(void *, void *, s32, s128, u8);

void NinjaChildEntity_create(u8 *self, s32 index, u8 kind, u8 active)
{
    u8 *obj = *(u8 **)(self + 4);
    /* matching device: separate the owner load from the slot address calculation. */
    __asm__("" : "+r"(obj));
    s128 pos = *(s128 *)(obj + 0x20);
    f32 y = *(f32 *)(obj + 0x5C);
    /* matching device: insert the scalar as the second packed lane. */
    v2di hi = __builtin_mips5900_pcpyud((v2di)pos, (v2di)pos);
    v2di lo;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(pos));
    s128 adjusted = (s128)__builtin_mips5900_pcpyld(hi, lo);
    u8 **slots = (u8 **)self;
    if (!slots[index + 15]) {
        u8 *entry = _Znwj(0x3B0);
        NinjaChildEntity_construct(entry, self, index, adjusted, kind);
        if (active)
            entry[0x378] = 1;
        slots[index + 15] = entry;
    }
}
