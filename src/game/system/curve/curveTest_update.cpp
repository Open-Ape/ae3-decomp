/*
 * A test of the curves for the developers. It stands alone because it needs more tricks than the rest of curve.cpp.
 */
#include "game/system/curve.h"
#include "game/system/curve_math.h"
#include "game/system/pad_input.h"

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
void DbgDraw_addLine(DbgDraw *, Floats from, Words fromColor, Floats to, Words toColor);    /* draws a line */
}

static inline Words color(f32 red, f32 green, f32 blue, f32 alpha)
{
    Words xy = pack(red, green);
    Words zw = pack(blue, alpha);
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Place {
    Floats v;
    Place() {}
};

static inline void drawLine(DbgDraw &lines, const Floats &a, const Floats &b, Words color)
{
    Floats to = b;
    Floats from = a;
    DbgDraw_addLine(&lines, from, color, to, color);
}

static inline u8 lowestBit(s32 flags)
{
    s32 bit = flags & 1;
    asm("" : "+r"(bit));        /* matching device: hides that it can only be 0 or 1. */
    return bit;
}

/* matching device: PadInput with the sticks as four numbers. */
struct Pad {
    s32 held, pressed;
    f32 leftX, leftY, rightX, rightY;
};

extern "C" {
void Matrix_construct(simd::Vector *matrix);   /* the constructor of a matrix */

extern const Pad pads_states;            /* the first controller */
extern bool curveTest_editing;          /* the sticks move something */
extern s32 curveTest_selected;          /* what: 0 to 3 a point, 4 the position on the curve */
extern f32 curveTest_position;
extern s8 curveTest_pointsReady;
extern Words curveTest_points[5];       /* the fifth is never used: it belongs to the position */
extern Words D_00744FF0, D_00745000, D_00745010;    /* the second to the fourth of them */
}

/*
 * Draws a curve with four points, and the tangent at one position in blue. TRIANGLE switches the editing on and off, L3 goes on
 * to the next point; both sticks move it. After the fourth point the left stick moves the position. Called once in
 * every frame, if anybody calls it: nothing does.
 */
extern "C" void curveTest_update()
{
    if (!curveTest_pointsReady) {
        f32 side = 20.0f, none = 0.0f;
        /* matching device: keep the larger number in t3, below the pairs that several points share. */
        register f32 far asm("t3");
        Words low = pack(side, side), front = pack(side, none);
        curveTest_points[0] = __builtin_mips5900_ppacw(front, low);         /* 20, 20, 20 */
        far = 50.0f;
        Words right, back;
        /* matching device: pack directly from t3. */
        asm("ppacw %0,%1,%2" : "=r"(right) : "r"(side), "r"(far));
        curveTest_points[1] = __builtin_mips5900_ppacw(front, right);       /* 50, 20, 20 */
        asm("ppacw %0,%1,%2" : "=r"(back) : "r"(none), "r"(far));
        curveTest_points[2] = __builtin_mips5900_ppacw(back, low);          /* 20, 20, 50 */
        curveTest_points[3] = __builtin_mips5900_ppacw(back, pack(-20.0f, side));   /* -20, 20, 50 */
        Words empty = pack(none, none);
        curveTest_points[4] = __builtin_mips5900_ppacw(empty, empty);
        /* matching device: a volatile store keeps its place between those of the points. */
        *(volatile s8 *)&curveTest_pointsReady = 1;
    }

    struct TestCurve : Curve {
        TestCurve(Words a, Words b, Words c, Words d)
        {
            Matrix_construct(points);
            Matrix_construct(differences);
            Curve_setFourPoints(this, (u128)a, (u128)b, (u128)c, (u128)d, false);
        }
    } curve(curveTest_points[0], D_00744FF0, D_00745000, D_00745010);
    Curve_drawDebug(&curve);

    Pad pad = pads_states;
    if (pad.pressed & PAD_TRIANGLE)
        curveTest_editing = !curveTest_editing;
    /* matching device: end the block here, so that the address of the points is made again below. */
    while (0) {}
    if (curveTest_editing) {
        if (pad.pressed & PAD_L3) {
            s32 next = curveTest_selected + 1;
            if (next >= 5)
                next = 0;
            curveTest_selected = next;
        }
        s128 *selected = (s128 *)&curveTest_points[curveTest_selected];
        Floats step = (Floats)color(pad.leftX + pad.rightX, -pad.rightY, pad.leftY, 0.0f);
        Floats moved = add((Floats)*selected, step);
        *selected = (s128)moved;
        if (curveTest_selected == 4) {
            f32 position = 0.0f;
            position = position >? curveTest_position - pad.leftY * 0.01f;
            curveTest_position = position;
            if (position >= 1.0f)
                curveTest_position = 1.0f;
        }
    }
    curve.known = 0;
    curve.position = curveTest_position;

    Place places[2];
    places[0].v = lowestBit(curve.known) ? (Floats)curve.point.quad : Curve_calculatePoint(&curve);
    places[1].v = (curve.known & CURVE_KNOWS_TANGENT) ? (Floats)curve.tangent.quad : Curve_calculateTangent(&curve);
    DbgDraw &lines = GetD_0072C6E0();
    drawLine(lines, places[0].v, add(places[0].v, places[1].v), color(0.0f, 0.0f, 1.0f, 1.0f));
}
