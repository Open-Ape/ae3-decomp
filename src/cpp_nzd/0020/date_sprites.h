/* The date drawn with digit sprites: shared by the fortune telling menu and the save menu, which are separate files of the
 * original program (each has its own copy of the texture names). */
#ifndef DATE_SPRITES_H
#define DATE_SPRITES_H
#include "common.h"

/* Names inferred from the date and digit textures and sprite field accesses. */
struct Sprite {
    s32 id;
    u32 flags;
    f32 x, y, cx, cy;
    u8 pad18[0xC];
    f32 sy;
    f32 otherX, otherY;
    u8 pad30[0x58];
    s32 tile;
};

struct Date {
    s32 year, month, day;
};

struct Calendar : Date {
    s32 hour, minute, second, weekday;
};

extern "C" {
extern s32 D_00649DC4, D_006354CC;
void func_001F7A90(Calendar *, s32, s32, s32);
void func_001F7B18(Calendar *, s32, s32, s32);
s32 sceScfGetDateNotation();
extern u8 D_006354D0;
s32 func_00288684(s32, const char *);
Sprite *func_002886C0(s32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, u8);
}

/* matching device: inline sprite allocation at each digit and separator. */
template<int group>
static inline __attribute__((always_inline)) Sprite *draw(s32 texture, f32 x, f32 y, s32 size)
{
    Sprite *s = func_002886C0(group);
    s->cx = x;
    s->cy = y;
    func_00288AB0(s, texture, size, size);
    s->flags &= ~2;
#ifndef VERSION_SCPS_15096
    s->sy = s->sy * D_00649DC4 * 0.002232142724f;
    s->otherY = s->otherY * D_00649DC4 * 0.002232142724f;
#endif
    func_00288BD4(s, 0, 1);
    return s;
}

struct Menu {
    u8 pad[0x12B4];
    Date *date;
    s32 month() const { return date->month; }
    s32 day() const { return date->day; }
    s32 year() const { return date->year; }
};

struct SaveMenu {
    u8 pad[0x744];
    Calendar date;
    u8 gap[0x810 - 0x760];
    struct Stamp {
        Date date;
        s32 hour, minute, second;
    } *stamp;
    s32 month() const { return date.month; }
    s32 day() const { return date.day; }
    s32 year() const { return date.year; }
};

/* matching device: inline the digit loop into both callers. */
template<int group, class T>
static inline __attribute__((always_inline)) void drawDate(T *self, f32 x, f32 y)
{
    s32 parts[3];
#ifdef VERSION_SCPS_15096
    s32 notation = sceScfGetDateNotation();
    if (notation == 0) {
        parts[0] = self->year();
        parts[1] = self->month();
        parts[2] = self->day();
    } else if (notation == 1) {
        parts[0] = self->month();
        parts[1] = self->day();
        parts[2] = self->year();
    } else {
        parts[0] = self->day();
        parts[1] = self->month();
        parts[2] = self->year();
    }
#else
    /* matching device: separate format tests preserve both branches. */
    if (D_006354D0) {
        parts[0] = self->day();
        parts[1] = self->month();
        parts[2] = self->year();
    } else if (D_006354CC == 2) {
        parts[0] = self->month();
        parts[1] = self->day();
        parts[2] = self->year();
    } else if (D_006354CC == 3) {
        parts[0] = self->month();
        parts[1] = self->day();
        parts[2] = self->year();
    } else {
        parts[0] = self->year();
        parts[1] = self->month();
        parts[2] = self->day();
    }
#endif

    s32 digits = func_00288684(group, "figure");
    for (s32 i = 0; i < 3; i++) {
        /* matching device: keep the texture live across all three date fields. */
        if (group == 4)
            asm("" : : "r"(digits));
        s32 div = 1000;
        if (parts[i] < 1000)
            div = 10;
        for (; div; div /= 10) {
            /* matching device: weight the divisor twice to retain s1 across allocation. */
            if (group == 5)
                asm("" : : "r"(digits), "r"(div), "r"(div));
            Sprite *s = draw<group>(digits, x, y, 20);
            s->tile = parts[i] / div;
            parts[i] %= div;
            x += 0.029296875f;
        }
        if (i < 2) {
            Sprite *s = draw<group>(digits, x, y, 20);
            s->tile = 10;
            x += 0.029296875f;
        }
    }
}

#endif
