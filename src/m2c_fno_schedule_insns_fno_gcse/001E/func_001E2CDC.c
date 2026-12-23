#include "text_letter.h"
unsigned long func_003B11D0(s32, s32, s32, s32, f32);

/* matching device: disable instruction scheduling before allocation and global common subexpression elimination. */
/* Gives a letter one of the ready-made looks. The later versions have a lighter red. */
#ifdef VERSION_SCPS_15096
void func_001E2CDC(LetterStyle *self, s32 look) {
    s32 red;
    s32 green;
    s32 blue;
    f32 q;

    switch (look) {
    case 101:
        green = 0;
        self->mode = 2;
        blue = 0;
        red = 0xC8;
        q = 1.0f;
pack:
        self->color = func_003B11D0(red, green, blue, 0x80, q);
        self->colored = 1;
        break;
    case 102:
        green = 0x14;
        self->mode = 2;
        q = 1.0f;
        red = 0x14;
blue128:
        blue = 0x80;
        goto pack;
    case 103:
        self->colored = 1;
        self->mode = 2;
        break;
    case 104:
        green = 0x80;
        self->mode = 2;
        q = 1.0f;
        red = 0x80;
        goto blue128;
    case 105:
        self->mode = 3;
        self->color = func_003B11D0(0x80, 0x80, 0x80, 0x80, 1.0f);
        self->colored = 0;
        break;
    }
}
#else
void func_001E2CDC(LetterStyle *self, s32 look) {
    s32 red;
    s32 green;
    s32 blue;
    f32 q;
    /* matching device: keep color in v0 across its uses. */
    register u64 color asm("v0");

    switch (look) {
    case 101:
        green = 0x28;
        self->mode = 2;
        blue = 0x28;
        red = 0xE6;
        q = 1.0f;
pack:
        color = func_003B11D0(red, green, blue, 0x80, q) << 0x20;
        /* matching device: retain the high word across the flag store. */
        __asm__("" : "+r"(color));
        self->colored = 1;
store:
        self->color = (s32) ((s64)color >> 0x20);
        break;
    case 102:
        green = 0x14;
        self->mode = 2;
        q = 1.0f;
        red = 0x14;
blue128:
        blue = 0x80;
        goto pack;
    case 103:
        self->colored = 1;
        self->mode = 2;
        break;
    case 104:
        green = 0x80;
        self->mode = 2;
        q = 1.0f;
        red = 0x80;
        goto blue128;
    case 105:
        self->mode = 3;
        color = func_003B11D0(0x80, 0x80, 0x80, 0x80, 1.0f) << 0x20;
        /* matching device: keep the surrounding instructions in order. */
        __asm__ volatile("" ::: "memory");
        self->colored = 0;
        goto store;
    }
}
#endif
