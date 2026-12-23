#include "common.h"

typedef struct {
    u8 pad0[0x145];
    u8 alt;
    u8 pad146[0xEFA];
    u8 a1040[0x80];
    u8 a10C0[0x780];
    u8 b1840[0x80];
    u8 b18C0[0x80];
    u8 b1940[0x80];
    u8 b19C0[0xD80];
    u8 c2740[0x10];
} boss_Pink;

void *func_00107118(s32, void *, void *, void *, void *, s32);
void func_0010CD14(void *);

void boss_Pink_virtual_50(boss_Pink *p)
{
    void *r;

    /* matching device: preserve the object for member addressing. */
    register boss_Pink *base asm("s0") = p;
    /* matching device: retain the register dependency. */
    __asm__("" : "+r"(base));
    if (!base->alt) {
        u8 *end = p->a10C0;
        r = func_00107118(0, p->a1040, end, 0, 0, 0);
    } else {
        r = func_00107118(0, base->b1840, base->b18C0, base->b1940, base->b19C0, 0);
    }
    func_0010CD14(r);
    func_0010CD14(base->c2740);
}
