#include "common.h"

struct Pair {
    s32 x, y;
};

/* Ten tables of 32 values, one entry per item of the menu; the table at 0x280 holds the needle positions. */
struct Layers {
    f32 a[5][32];
    f32 needle[32];
    f32 b[4][32];
    f32 get(s32 i) const { return needle[i]; }
    void set(s32 i, f32 v) { needle[i] = v; }
};

struct Menu {
    s32 key;
    Layers layers;
    u8 pad504[4];
};

struct Item {
    u8 pad0[0x74];
    u32 color[4];
    void setColor(u32 c)
    {
        color[0] = c;
        color[1] = c;
        color[2] = c;
        color[3] = c;
    }
};

struct Cursor {
    u8 pad0[0x1C];
};

struct Self {
    u8 pad0[0x23C];
    Menu menu;
    Menu gauges[2];
    Menu others[2];
    u8 pad1B64[0x2C];
    Cursor cursors[2];
    s32 owned[2][8];
    u8 pad1C08[0x14];
    s32 ready[2][2];
    f32 phase;
    s32 *players;
};

extern "C" {
Pair *CursorGrid_getPlace(Cursor *);
Item *GameLayoutSet_getSprite(Menu *, s32, s32);
f32 fastSin(f32);
u32 fptoui(f32);
extern f32 game_pictureRate;
extern f32 D_00696690[];
}

/* The ratings: [2][8] records of a code followed by six values. The negated -1 skips the code; written as + 1, the
   offset is folded into the table's address. */
static inline f32 Rating(s32 n)
{
    f32 *p = &D_00696690[n - -1];
    return *p;
}

static inline f32 Abs(f32 x)
{
    f32 r;
    /* matching device: schedule the absolute value after the limit constant. */
    __asm__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Moves the needles of one player towards the ratings of the selected entry and makes the unready slots pulse. */
extern "C" void ApeThrowSelect_updateRatings(Self *self, s32 who, bool snap)
{
    Pair cell;
    f32 d, target;
    s32 order[2][3] = { { 0, 1, 2 }, { 0, 2, 4 } };

    self->phase += 6.2831855f / (game_pictureRate * 0.5f);
    if (self->phase >= 6.2831855f)
        self->phase -= 6.2831855f;
    u32 v = fptoui(128.0f - (fastSin(self->phase) + 0.5f) * 24.0f);
    u32 color = 0x80000000 | (v << 16) | (v << 8) | v;

    cell = *CursorGrid_getPlace(&self->cursors[0]);
    s32 first = cell.x + cell.y * 2;
    for (s32 i = 0; i < 3; i++) {
        target = self->owned[who][first] ? Rating(who * 56 + first * 7 + order[who][i]) : 0.0f;
        d = snap ? 0.0f : target - self->gauges[who].layers.get(i + 3);
        /* matching device: an extra use of the step gives it the first float register. */
        __asm__("" : "+f"(d));
        f32 distance = Abs(d);
        if (distance > 10.0f) {
            d = d < 0.0f ? -4.0f : 4.0f;
        } else if (distance > 1.0f) {
            d *= 0.39999998f;
        } else {
            self->gauges[who].layers.set(i + 3, target);
            d = 0.0f;
        }
        target = self->gauges[who].layers.get(i + 3) + d;
        self->gauges[who].layers.set(i + 3, target);
        if (self->ready[who][0])
            GameLayoutSet_getSprite(&self->menu, 4, 0)->setColor(0x80808080);
        else
            GameLayoutSet_getSprite(&self->menu, 4, 0)->setColor(color);
    }

    if (*self->players == 2) {
        cell = *CursorGrid_getPlace(&self->cursors[1]);
        s32 second = cell.x + cell.y * 2;
        for (s32 i = 0; i < 3; i++) {
            target = self->owned[who][second] ? Rating(who * 56 + second * 7 + order[who][i]) : 0.0f;
            d = snap ? 0.0f : target - self->gauges[who].layers.get(i + 8);
            /* matching device: an extra use of the step gives it the first float register. */
            __asm__("" : "+f"(d));
            f32 distance = Abs(d);
            if (distance > 10.0f) {
                d = d < 0.0f ? -4.0f : 4.0f;
            } else if (distance > 1.0f) {
                d *= 0.39999998f;
            } else {
                self->gauges[who].layers.set(i + 8, target);
                d = 0.0f;
            }
            target = self->gauges[who].layers.get(i + 8) + d;
            self->gauges[who].layers.set(i + 8, target);
            if (self->ready[who][1])
                GameLayoutSet_getSprite(&self->menu, 5, 0)->setColor(0x80808080);
            else
                GameLayoutSet_getSprite(&self->menu, 5, 0)->setColor(color);
        }
    }
}
