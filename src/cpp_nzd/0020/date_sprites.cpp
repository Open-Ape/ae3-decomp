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
    s->sy = s->sy * D_00649DC4 * 0.002232142724f;
    s->otherY = s->otherY * D_00649DC4 * 0.002232142724f;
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

/* matching device: -mno-check-zero-division for the nonzero digit divisors. */
extern "C" void func_00202488(Menu *self, f32 x, f32 y)
{
    s32 label = func_00288684(4, "menu_date");
    draw<4>(label, x, y, -1);
    x += 0.15234375f;
    drawDate<4>(self, x, y);
}

/* matching device: -mno-check-zero-division for the nonzero digit divisors. */
extern "C" void func_001FC0E8(SaveMenu *self, f32 x, f32 y)
{
    func_001F7A90(&self->date, self->stamp->date.year, self->stamp->date.month, self->stamp->date.day);
    func_001F7B18(&self->date, self->stamp->hour, self->stamp->minute, self->stamp->second);
    /* matching device: retain the label in s2 while allocating the sprite. */
    register s32 label asm("s2") = func_00288684(5, "menu_date");
    asm("" : "+r"(label));
    draw<5>(label, x, y, -1);
    x += 0.15234375f;
    sceScfGetDateNotation();
    drawDate<5>(self, x, y);
}
