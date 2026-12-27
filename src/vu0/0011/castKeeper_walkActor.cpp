/* matching device: -mvu0-use-vf1-vf31 enables the stick direction math. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

extern "C" s128 simd_Vector_with(s128, s32, f32);

struct Point;

/* The selector keeps the vector address and its lane number on the stack. */
struct Lane {
    Point *const p;
    const s32 index;
    Lane(Point *p, s32 i) : p(p), index(i) {}
    operator f32() const;
    void operator=(f32 value) const;
};

struct Point {
    s128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    s128 shifted;
    f32 value;
    /* matching device: shift the requested word down after the three EE delay slots. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(p->q));
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

inline void Lane::operator=(f32 value) const { p->q = simd_Vector_with(p->q, index, value); }

static inline s128 setY(s128 v, f32 y)
{
    Pair xy;
    /* matching device: replace the Y lane while keeping X, Z and W. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(zw, xy);
}

/* The compiler converts between the two 128-bit modes only through a variable. */
static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec vec(s128 v) { return (Vec)v; }

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

struct Matrix { s128 row[4]; };

/* The same matrix, copied row by row. */
struct Rows {
    s128 row[4];
    Rows() {}
    Rows(const Rows &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
    Rows &operator=(const Rows &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
        return *this;
    }
};

struct Pad { u8 pad0[8]; f32 x, y; };

extern "C" {
extern Pad pads_states;
extern void *D_0064943C;
extern s32 D_006318B0;
extern s128 D_0072DEC0, D_0072DED0, D_0072DEE0, D_0072DEF0;
extern s128 D_0072DF00, D_0072DF10, D_0072DF20, D_0072DF30, D_0072DF40, D_0072DF50;
s128 castKeeper_getActorPosition(void *, s32);
void castKeeper_setActorPosition(void *, s32, s128);
void castKeeper_setActorDirection(void *, s32, s128);
f32 castKeeper_playMotion(void *, s32, s32, f32);
s32 castKeeper_isBeyondEdge(s128, s128, s128);
void ButtonHelp_drawFloorLine(void *, s128, s128);
void *buttonHelp_getInstance(s32);
const Matrix *SceneCamera_getMatrix(void *);
void Matrix_construct(Rows *);
Rows *Matrix_invert(Rows *, const Matrix *);
}

static inline Rows inverse(const Matrix &m)
{
    Rows r;
    Matrix_construct(&r);
    return Rows(*Matrix_invert(&r, &m));
}

/* Draws one side of an outline. The points are read after the context call. */
#define line(a, b) ButtonHelp_drawFloorLine(buttonHelp_getInstance(0), a, b)

/* Moves a cast member with the stick and keeps it inside the outline of the chosen area. */
extern "C" void castKeeper_walkActor(void *cast, s32 index, u8 bounded, s32 area)
{
    /* matching device: the lane numbers live in registers from the start of the function. */
    s32 xLane = 0;
    s32 zLane = 2;
    Pad *pad = &pads_states;
    Point pos, dir;
    pos.q = castKeeper_getActorPosition(cast, index);
    Matrix view = *SceneCamera_getMatrix(D_0064943C);
    Rows &rows = (Rows &)view;
    rows = inverse(view);
    f32 x = pad->x;
    f32 y = pad->y;
    Vec v = sub(scale(vec(rows.row[0]), x), scale(vec(rows.row[2]), y));
    dir.q = bits(normalized(vec(setY(bits(v), 0.0f))));
    f32 ax = x;
    f32 ay = y;
    if (ax < 0.0f)
        ax = -ax;
    if (ay < 0.0f)
        ay = -ay;
    f32 speed = __builtin_sqrtf(ax + ay);
    speed = speed <? 1.0f;
    pos[xLane] = pos[xLane] + dir[xLane] * speed;
    pos[zLane] = pos[zLane] + dir[zLane] * speed;
    castKeeper_setActorDirection(cast, index, dir.q);
    if (bounded) {
        s32 inside = 1;
        if (area == 1) {
            line(D_0072DEC0, D_0072DED0);
            line(D_0072DED0, D_0072DEE0);
            line(D_0072DEE0, D_0072DEF0);
            line(D_0072DEF0, D_0072DEC0);
            if (castKeeper_isBeyondEdge(D_0072DEC0, D_0072DED0, pos.q)) inside = 0;
            if (castKeeper_isBeyondEdge(D_0072DED0, D_0072DEE0, pos.q)) inside = 0;
            if (castKeeper_isBeyondEdge(D_0072DEE0, D_0072DEF0, pos.q)) inside = 0;
            if (castKeeper_isBeyondEdge(D_0072DEF0, D_0072DEC0, pos.q)) inside = 0;
        } else if (area == 2) {
            line(D_0072DF00, D_0072DF10);
            line(D_0072DF10, D_0072DF20);
            line(D_0072DF20, D_0072DF30);
            line(D_0072DF30, D_0072DF40);
            line(D_0072DF40, D_0072DF50);
            line(D_0072DF50, D_0072DF00);
            if (castKeeper_isBeyondEdge(D_0072DF00, D_0072DF10, pos.q)) inside = 0;
            if (castKeeper_isBeyondEdge(D_0072DF10, D_0072DF20, pos.q)) inside = 0;
            if (castKeeper_isBeyondEdge(D_0072DF20, D_0072DF30, pos.q)) inside = 0;
            if (castKeeper_isBeyondEdge(D_0072DF30, D_0072DF40, pos.q)) inside = 0;
            if (castKeeper_isBeyondEdge(D_0072DF40, D_0072DF50, pos.q)) inside = 0;
            if (castKeeper_isBeyondEdge(D_0072DF50, D_0072DF00, pos.q)) inside = 0;
        }
        if (inside)
            castKeeper_setActorPosition(cast, index, pos.q);
    }
    s32 pace = 0;
    if ((s32)(speed * 100.0f))
        pace = speed <= 0.38f ? 1 : 2;
    if (D_006318B0 != pace) {
        if (pace == 0)
            castKeeper_playMotion(cast, index, 1, 1.0f);
        if (pace == 1)
            castKeeper_playMotion(cast, index, 2, 1.0f);
        if (pace == 2)
            castKeeper_playMotion(cast, index, 3, 1.0f);
    }
    D_006318B0 = pace;
}

#undef line
