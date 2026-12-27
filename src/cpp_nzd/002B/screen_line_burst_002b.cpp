/* matching device: -mno-check-zero-division for the frame remainder. */
#include "common.h"

/* Layout inferred from the line endpoints, offsets and frame counter. */
struct Line { s16 x0, y0, x1, y1; };
struct Offset { f32 x, y; };
struct Effect { u8 pad[0x60]; s32 frame, phase; };
/* A packet quadword. The integer view lets the packet stores alias every other access. */
union Qword {
    u128 q;
    struct { u64 low, high; };
    s32 words[4];
};

extern "C" {
extern const Line D_00693222[];
extern const Offset D_006935E8[];
extern s32 pictureHeight;
f32 powf(f32, f32);
u32 mgsGameoverScreen_getLineColor(s32, s32);
Qword *mgsGameoverScreen_writeLine(Qword *, u32, u32, f32, f32, f32, f32);
Qword *mgsGameoverScreen_writeQuad(Qword *, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
void mgsGameoverScreen_copyQuadwords(Qword *, const Qword *, s32);
}

/* matching device: each packet quadword joins two 64-bit values in a fresh register. */
static inline u128 word(u64 lo, u64 hi)
{
    u128 q;
    asm volatile("pcpyld %0,%1,%2" : "=r"(q) : "r"(hi), "r"(lo));
    return q;
}

static inline Qword *state(Qword *p, u64 reg, u64 value)
{
    p[0].q = word(0x10000002, 0x5000000211000000ULL);
    p[1].q = word(0x1000000000008001ULL, 0xE);
    p[2].q = word(value, reg);
    return p + 3;
}

/* Turns a distance from the centre of the screen into an intensity. */
static inline void fade(s32 &i)
{
    i = __builtin_abs(i);
    i = 255 - i;
    if (i > 255)
        i = 255;
}

static inline void dmaDirect(Qword *tag, s32 size)
{
    u64 high = (u64)(size | 0x50000000) << 32;
    u64 low = 0x10000000ULL | (u16)size;
    tag->low = low;
    tag->high = high;
}

static inline void regList(Qword *tag, s32 loops, u64 control, u64 list)
{
    u64 low = loops;
    low |= 0x8000;
    low |= control;
    tag->low = low;
    tag->high = list;
}

/* Draws 120 screen lines whose end points shake and fade with the frame counter, then the quads collected in the
 * scratchpad. */
extern "C" Qword *mgsGameoverScreen_drawLines(Effect *effect, Qword *p)
{
    const Line *line = D_00693222;
    const Offset *offset = D_006935E8;
    Qword *scratch = (Qword *)0x70000000;
    s32 animated;
    /* matching device: both powers share one variable. */
    f32 k;
    s32 lines = 0;
    s32 quads = 0;

    p = state(p, 0x42, 0x8000000044ULL);
    p = state(p, 0x47, 0x3000E);
    p = state(p, 0, 0xCA);
    Qword *header = p;
    header->low = 0x10000000;
    header->high = 0x5000000000000000ULL;
    p += 2;
    s32 phase = effect->phase;
    if (phase > 0 && effect->frame % 3 == 0)
        effect->phase = phase < 136 ? phase + 2 : 0;
    animated = 1;
    if (!phase) {
        animated = 0;
        phase = 16;
    }

    f32 xScale = 1.5999999f;
    f32 yScale = pictureHeight * 0.0041666664f;
    for (s32 i = 0; i < 120; ++i, ++line, ++offset) {
        f32 dx = 0, dy = 0;
        if (animated) {
            if (phase < 8) {
                k = powf(-2.0f, phase);
                dx = offset->x * k;
                dy = offset->y * k;
                if (i % 4 == 2) {
                    dx = -dx;
                    dy = -dy;
                }
            }
            if (--phase < 0)
                break;
        }
        ++lines;
        f32 x0 = line->x0 + dx - 160.0f;
        f32 y0 = line->y0 + dy - 120.0f;
        f32 x1 = line->x1 + dx * 2 - 160.0f;
        f32 y1 = line->y1 + dy * 2 - 120.0f;
        s32 a = (s32)x0;
        fade(a);
        s32 b = (s32)x1;
        fade(b);
        x0 *= xScale;
        y0 *= yScale;
        x1 *= xScale;
        y1 *= yScale;
        a = mgsGameoverScreen_getLineColor(a, phase);
        b = mgsGameoverScreen_getLineColor(b, phase);
        p = mgsGameoverScreen_writeLine(p, a, b, x0, y0, x1, y1);

        if (phase >= 8 && phase < 14) {
            quads += 2;
            k = powf(-2.0f, phase - 6);
            f32 mx = (x0 + x1) * 0.5f;
            f32 my = (y0 + y1) * 0.5f;
            dy = offset->x * k;
            dx = -offset->y * k;
            scratch = mgsGameoverScreen_writeQuad(scratch, 0x80000000, 0x80804000,
                                    x1 - dx, y1 - dy, x0 - dx, y0 - dy, mx, my, x0 + dx, y0 + dy);
            scratch = mgsGameoverScreen_writeQuad(scratch, 0x80000000, 0x80804000,
                                    x1 - dx, y1 - dy, x1 + dx, y1 + dy, mx, my, x0 + dx, y0 + dy);
        }
    }

    dmaDirect(header, lines * 2 + 1);
    ++header;
    regList(header, lines, 0x4400000000000000ULL, 0x51D1);
    /* matching device: the PRIM register number is set before the test of the count. */
    u64 prim = 0;
    if (quads) {
        p = state(p, 0x42, 0x8000000048ULL);
        p = state(p, prim, 0x4C);
        s64 n = quads;
        s32 size = quads * 4 + 1;
        p->low = 0x10000000ULL | (u16)size;
        p->high = (u64)(size | 0x50000000) << 32;
        p++;
        p->low = n | 0x8000 | 0x8400000000000000ULL;
        p->high = 0x5151D1D1;
        p++;
        mgsGameoverScreen_copyQuadwords(p, (Qword *)0x70000000, quads * 4);
        p += quads * 4;
    }
    return p;
}
