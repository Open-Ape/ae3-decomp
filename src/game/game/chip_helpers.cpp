/*
 * Small helpers for the items that lie in a stage: a label for testing, and whether a point is in water.
 */
#include "game/game/chip_helpers.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long DoubleWords __attribute__((vector_size(16)));

/* A place with a danger in it, or just water: made by the stage. */
struct Volume {
    u32 kind;                       /* 0 a deep fall, 1 water, 2 hot water, 4 lava */
    f32 top;                        /* height of its upper side */
};

enum { VOLUME_WATER = 1 };

struct DebugDraw;

extern "C" {
Volume *attrVolumes_find(u128 point);                      /* the volume at a point, or 0 */
void DbgDraw_construct(DebugDraw *self) throw();            /* constructor */
void DbgDraw_addSphere(DebugDraw *self, Words position, Words color, s32, f32 size) throw();   /* a mark */
void DbgDraw_addTextWithDepth(DebugDraw *self, Words position, const char *text, s32) throw();        /* a text in the world */
}

/* What draws marks and texts for testing. There is one, made when it is needed. */
struct DebugDraw {
    u8 unknown_00[0x10];

    DebugDraw() { DbgDraw_construct(this); }
};

inline DebugDraw &debugDraw()
{
    static DebugDraw draw;
    return draw;
}

/* matching device: single instructions that have no form in C: two numbers side by side, the second number of a vector, and a
 * vector with another second number. */
static inline u128 packPair(f32 high, f32 low)
{
    u128 pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

static inline Words makeVector(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = packPair(y, x);
    u128 zw = packPair(w, z);
    return __builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline f32 getY(Words vector)
{
    f32 y;
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w(vector)));
    return y;
}

static inline Words setY(Words vector, f32 y)
{
    Words xy;
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(vector));
    return (Words)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((DoubleWords)vector, (DoubleWords)vector), (DoubleWords)xy);
}

extern "C" {

void chip_drawLabel(u128 point, s32 kind)
{
    Words position = (Words)point;
    f32 height = 3.0f;
    const char *labels[CHIP_KIND_COUNT] = {
        "CHIP1", "CHIP5", "CHIP10", "CHIP100", "LIFE", "LIFE_FULL", "AMMO_NORMAL", "AMMO_BOMB", "AMMO_HOMING", "1UP", "ENERGY", "ENERGY_FULL"
    };
    f32 none = 0.0f;
    f32 full = 1.0f;
    f32 half = 0.5f;
    Words colors[CHIP_KIND_COUNT];      /* red, green, blue, opacity */
    colors[CHIP_1] = makeVector(none, none, full, full);
    colors[CHIP_5] = makeVector(none, full, none, full);
    colors[CHIP_10] = makeVector(none, full, full, full);
    colors[CHIP_100] = makeVector(full, none, none, full);
    colors[CHIP_LIFE] = makeVector(full, none, full, full);
    colors[CHIP_LIFE_FULL] = makeVector(full, full, none, full);
    colors[CHIP_AMMO_NORMAL] = makeVector(full, full, full, full);
    colors[CHIP_AMMO_BOMB] = makeVector(none, none, half, full);
    colors[CHIP_AMMO_HOMING] = makeVector(none, half, none, full);
    colors[CHIP_1UP] = makeVector(none, full, none, full);
    colors[CHIP_ENERGY] = makeVector(none, none, full, full);
    colors[CHIP_ENERGY_FULL] = makeVector(none, none, full, full);
    /* matching device: the list has a name of its own; colors[kind] adds the two parts of the address the other way round. */
    const Words *list = colors;
    DebugDraw &draw = debugDraw();
    const Words *color = list + kind;
    DbgDraw_addSphere(&draw, position, *color, 0, full);
    DbgDraw_addTextWithDepth(&draw, setY(position, getY(position) + height), labels[kind], -1);
}

s32 isInWater(u128 point)
{
    Volume *volume = attrVolumes_find(point);
    s32 inWater = 0;
    if (volume)
        inWater = volume->kind == VOLUME_WATER;
    return inWater;
}

/* Nobody calls it. */
f32 getSurfaceAbove(u128 point)
{
    Volume *volume = attrVolumes_find(point);
    return volume ? volume->top : getY((Words)point);
}

}
