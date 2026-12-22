/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations of the Japanese version. */
#include "common.h"

/* func_0059E4E0: the start of a state; its part for every frame is func_0059E678. Draws a small angle and starts two
 * tracks, the second one for the playback scale. The layouts are inferred from these two functions, func_0059DF70 and
 * func_0059E8D0; the field names are guesses. */
typedef f32 (*Curve)(f32);
struct Track {
    f32 time, duration;
    Curve curve;
    f32 current, start, end;
};
struct List { u8 pad[0x18]; u32 kind; };
struct Actor { u8 pad[0x40C]; struct List *list; };
struct Motion { u8 pad[0x34]; f32 scale; };
struct Node { u8 pad[0x148]; struct Motion *motion; };
struct Handle { u8 pad[8]; struct Node *node; };
struct Action {
    u8 pad[0x20];
    struct Actor *actor;
    u8 pad24[0x5C - 0x24];
    f32 angle;
    u8 pad60[0x74 - 0x60];
    f32 time;
    u8 pad78[0x128 - 0x78];
    struct Track track128;
    u8 pad140[0x1D2 - 0x140];
    s8 fallen;
    u8 pad1D3[0x1E0 - 0x1D3];
    struct Track scale;
    u8 pad1F8[0x200 - 0x1F8];
    f32 elapsed;
};
struct Random;

extern struct Random D_00698E48;
struct Handle *func_00344D90(struct Actor *);
void func_00345520(struct Actor *, f32);
f32 func_0036F548(struct Random *, f32, f32);
f32 func_0057F64C(f32);
f32 func_0057F658(f32);
void func_0059E768(struct Action *);

/* randomRange() is a random number between two limits, as in random_range.h. The Japanese version draws it in place; the
   text of that header does not give the retail code here, because of the conversion in lowWord(). */
#ifdef VERSION_SCPS_15096
/* The low vector word as a float.
   matching device: the vector is passed as a 128-bit integer. The conversion is a copy of its own, and the first of
   the three draws in a row keeps that copy in a general register. */
static inline f32 lowWord(u128 v)
{
    f32 value;
    /* matching device: read the word without a conversion. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

/* A random number from 0 up to 1, drawn from the VU0 generator. */
static inline f32 drawUnit(void)
{
    typedef float Lanes __attribute__((vector_size(16)));
    /* matching device: vf0 supplies the constant 1. */
    register Lanes one asm("vf0");
    Lanes drawn;
    /* matching device: draw with an asm statement, so that the subtraction follows directly. The number is read as
       well as written, which keeps its register free of the values before it. */
    __asm__ volatile("vrnext.x %0,R" : "+j"(drawn));
    drawn = __builtin_mips5900_vsubbc(1, drawn, one, 8, drawn);
    return lowWord((u128)drawn);
}

static inline f32 randomRange(f32 low, f32 high)
{
    f32 unit = drawUnit();
    return low + (high - low) * unit;
}
#else
static inline f32 randomRange(f32 low, f32 high) { return func_0036F548(&D_00698E48, low, high); }
#endif

static inline f32 minimum(f32 a, f32 b)
{
    f32 result;
    /* matching device: keep the EE minimum for constant durations. */
    __asm__("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/* Holds a track at one value, then starts it towards another.
   matching device: a macro, so that every field keeps its offset from the action. */
#define START_TRACK(track, from, to, length, shape) \
    do { \
        (track).time = (track).duration = 0.0f; \
        (track).start = (track).end = (track).current = (from); \
        (track).end = (to); \
        (track).duration = (length); \
        (track).time = minimum((track).time, (length)); \
        (track).curve = (shape); \
    } while (0)

void func_0059E4E0(struct Action *self)
{
    struct Actor *actor = self->actor;
    func_00344D90(actor)->node->motion->scale = 1.0f;
    func_00345520(actor, -78.0f);
    self->time = 0.0f;
    self->angle = randomRange(-0.05235987f, 0.05235987f);
    START_TRACK(self->track128, 0.0f, 0.3f, 0.7f, func_0057F658);
    if (actor->list->kind - 16 >= 2) {
        f32 from = randomRange(0.3f, 1.0f);
        f32 to = randomRange(0.25f, 0.5f);
        f32 length = randomRange(0.4f, 0.6f);
        START_TRACK(self->scale, from, to, length, func_0057F64C);
    }
    self->elapsed = 0.0f;
    func_0059E768(self);
    self->fallen = 0;
}
