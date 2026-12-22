/* Lays out the birthday list of the fortune menu: hides every entry, places the visible seven and lights the
   scroll arrows. Names are inferred from the date helpers and the row positions. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: ppacw written directly; the 128-bit integer result keeps the retail register copy. */
    v4si xy;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    s128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((v4si)zw, xy);
}

struct B_001F7964;
extern "C" void func_001F792C(B_001F7964 *) throw();

struct Sprite {
    s32 id;
    u32 flags;
    u8 pad08[8];
    f32 x, y;

    void setPosition(f32 left, f32 top)
    {
        x = left;
        y = top;
    }
};

struct Row {
    s32 unk0;
    f32 x, y;
};

struct B_001F7964 {
    s32 fields[7];
    B_001F7964() { func_001F792C(this); }
    ~B_001F7964() throw();
};

enum { DAYS = 31, VISIBLE = 7 };

struct Fortune {
    u8 pad0000[0x12F0];
    s32 month;
    u8 pad12F4[0x131C - 0x12F4];
    s32 numbers[DAYS];
    s32 names[DAYS];
    Sprite *panels[DAYS];
    u8 pad1490[0x14F0 - 0x1490];
    Sprite *up, *down;
    u8 pad14F8[0x1518 - 0x14F8];
    s32 first;
};

extern "C" {
extern Row D_006475F0[VISIBLE];
void func_001F7A90(B_001F7964 *, s32, s32, s32) throw();
s32 func_001F7A34(B_001F7964 *) throw();
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_001E7510(void *, v4si);
void func_001E7614(void *, v4si, u8);
}

extern "C" void func_001FF24C(Fortune *self)
{
    for (s32 i = 0; i < DAYS; i++) {
        v4si hidden = Vec4(-100.0f, -100.0f, 1.0f, 1.0f);
        func_001E7614(func_003704E8(self->numbers[i]), hidden, 0);
        if ((u8)func_0037052C(self->names[i])) {
            func_001E7614(func_003704E8(self->names[i]), hidden, 0);
        }
        self->panels[i]->setPosition(2.0f, 2.0f);
    }
    s32 day = self->first;
    for (s32 i = 0; i < VISIBLE; i++, day++) {
const Row *const &base = D_006475F0;
const f32 &x = D_006475F0[i].x;
const f32 &y = D_006475F0[i].y;
        func_001E7510(func_003704E8(self->numbers[day]), Vec4(x + 0.109375f, y + 0.011160714f, 1.0f, 1.0f));
        if ((u8)func_0037052C(self->names[day])) {
            func_001E7510(func_003704E8(self->names[day]), Vec4(x + 0.3125f, y + 0.013392856f, 1.0f, 1.0f));
        }
        self->panels[day]->setPosition(x + 0.69140625f, y);
    }
    if (self->first == 0) {
        self->up->flags &= ~4;
    } else {
        self->up->flags |= 4;
    }
    B_001F7964 date;
    func_001F7A90(&date, 2004, self->month + 1, 1);
    if (self->first == func_001F7A34(&date) - VISIBLE) {
        self->down->flags &= ~4;
    } else {
        self->down->flags |= 4;
    }
}
