/*
 * Draws a curve with the debug lines. It stands alone because the loop needs more tricks than the rest of curve.cpp.
 */
#include "game/system/curve.h"
#include "game/system/curve_math.h"

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *);   /* its constructor */

/* The debug lines: one object for the whole game, made by the first function that draws. */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

extern "C" {
void DbgDraw_addLine(DbgDraw *, Words from, Words fromColor, Words to, Words toColor);    /* draws a line */
}

static inline Words color(f32 red, f32 green, f32 blue, f32 alpha)
{
    Words xy = pack(red, green);
    Words zw = pack(blue, alpha);
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Place {
    Words v;
    Place() {}
};

static inline void drawLine(DbgDraw &lines, const Words &a, const Words &b, Words color)
{
    Words to = b;
    Words from = a;
    DbgDraw_addLine(&lines, from, color, to, color);
}

static inline u8 lowestBit(s32 flags)
{
    s32 bit = flags & 1;
    asm("" : "+r"(bit));        /* matching device: hides that it can only be 0 or 1. */
    return bit;
}

static inline bool advance(Curve *self, f32 part)
{
    self->known = 0;
    self->position += part;
    if (self->position >= 1.0f) {
        self->position = 1.0f;
        return true;
    }
    return false;
}

/* The lines between the points in red, the curve in green: from its position in steps of 0.1. The last piece, up to the end, is not
 * drawn. Afterwards the position is the same as before. */
extern "C" void Curve_drawDebug(Curve *self)
{
    const Words *points = (const Words *)self->points;
    f32 one = 1.0f;
    Words red = color(one, 0.0f, 0.0f, 1.0f);
    Words green = color(0.0f, 1.0f, 0.0f, 1.0f);
    DbgDraw &lines = GetD_0072C6E0();
    drawLine(lines, points[0], points[1], red);
    drawLine(lines, points[1], points[2], red);
    if (lowestBit(self->kind))  /* CURVE_FOUR_POINTS */
        drawLine(lines, points[2], points[3], red);
    f32 before = self->position;
    Place places[2];
    places[0].v = lowestBit(self->known) ? *(const Words *)&self->point : (Words)Curve_calculatePoint(self);
    while (!advance(self, 0.1f)) {
        /* matching device: read the place before in t7, in front of the test. */
        asm("" : "+m"(places[0]));
        register Words last asm("t7") = places[0].v;
        asm("" : "+r"(last));
        places[1].v = last;
        /* matching device: test the lowest bit in t6. */
        register s32 known asm("t6") = self->known & CURVE_KNOWS_POINT;
        asm("" : "+r"(known));
        places[0].v = (u8)known ? *(const Words *)&self->point : (Words)Curve_calculatePoint(self);
        drawLine(lines, places[0].v, places[1].v, green);
    }
    self->position = before;
    self->known = 0;
}
