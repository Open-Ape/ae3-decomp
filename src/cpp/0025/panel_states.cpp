// Panel: the state machine that slides, swings and fades the panel in, then out again.
#include "common.h"

typedef int v4si __attribute__((mode(V4SI)));

struct Vec4;
extern "C" u128 func_0044BD80(u128 v, s32 lane, f32 value); /* returns v with one lane replaced */

/* Proxy for one float of a vector. */
struct Lane {
    Vec4 *const v;
    const s32 i;
    Lane(Vec4 *p, s32 n) : v(p), i(n) {}
    Lane(Vec4 *p, s32 n, u32 &word);
    operator f32() const;
    void operator=(f32 f) const;
};

struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
    Lane At(s32 i, u32 &word) { return Lane(this, i, word); }
};

/* Shifts the wanted lane down to the low word.
   matching device: the variable shift has no C form; the nops are part of the retail sequence. */
static inline u128 LaneBits(const Lane &l)
{
    u128 t;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(l.i * 4), "r"(l.v->q));
    return t;
}

inline Lane::operator f32() const
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(LaneBits(*this)));
    return f;
}

inline void Lane::operator=(f32 f) const { v->q = func_0044BD80(v->q, i, f); }

/* matching device: the empty asm ties the loaded word to the vector store before it, so the index store is scheduled
   where retail has it. */
inline Lane::Lane(Vec4 *p, s32 n, u32 &word) : v(p)
{
    asm("" : "+r"(word) : "m"(*v));
    *(s32 *)&i = n;
}

/* matching device: vectors are packed as v4si and stored through this union, which may alias the u128 fields. */
union VecBits {
    v4si w;
    u128 q;
};

/* matching device: ppacw through asm for the two pairs, which fixes the packing order. */
static inline v4si Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline void Set(Vec4 &v, f32 x, f32 y, f32 z, f32 w) { ((VecBits *)&v)->w = Pack(x, y, z, w); }

struct Range {
    Vec4 v[3];
};

/* A panel that slides between two places, swings around each of them and fades between two colours. */
struct Panel {
    u8 pad0[0x38];
    f32 posX, posY;      /* 38 */
    u8 pad40[0x34];
    u32 tint;            /* 74: RGBA bytes */
    u8 pad78[0x2C];
    s32 started;         /* A4: the current state has been set up */
    s32 state;           /* A8 */
    u8 padAC[4];
    Vec4 slide;          /* B0: slide per frame */
    Vec4 angle;          /* C0 */
    Vec4 speed;          /* D0 */
    Vec4 decay;          /* E0: swing amount, 1 to 0 */
    Vec4 rate;           /* F0: seconds the swing takes to die out */
    Vec4 turn;           /* 100 */
    f32 time;            /* 110 */
    u8 pad114[0xC];
    Vec4 color;          /* 120: tint as floats */
    Vec4 fade;           /* 130: colour change per frame */
    Vec4 place[2];       /* 140 */
    f32 slideTime[2];    /* 160 */
    u8 pad168[8];
    Vec4 look[2];        /* 170: end colours */
    f32 fadeTime;        /* 190 */
    u8 pad194[4];
    f32 timeLimit[2];    /* 198: -1 means no limit */
    Vec4 radius[2];      /* 1A0 */
    Range kick[2];       /* 1C0: swing speeds: start, half turn, full turn */
    Range drag[2];       /* 220: swing rates: start, half turn, full turn */
    s32 dampedSwing[2];  /* 280 */
};

extern "C" {
extern f32 D_00635484; /* frames per second */
extern f32 D_00635488; /* seconds per frame */
bool func_002589D4(Panel *p, u128 look);  /* fades towards look; true when there */
bool func_00258D10(Panel *p, u128 place); /* slides towards place; true when there */
bool func_00258E98(Panel *p, s32 k);      /* swings around place k; true when at rest */

static inline void StartSlide(Panel *p, s32 k)
{
    p->slide[0] = p->place[0][0] - p->place[1][0];
    p->slide[1] = p->place[0][1] - p->place[1][1];
    p->slide[0] = p->slide[0] / (D_00635484 * p->slideTime[k]);
    p->slide[1] = p->slide[1] / (D_00635484 * p->slideTime[k]);

    p->color[0] = (f32)(p->tint & 0xFF);
    u32 tint = p->tint;
    p->color.At(1, tint) = (f32)((tint >> 8) & 0xFF);
    p->color[2] = (f32)((p->tint >> 16) & 0xFF);
    p->color[3] = (f32)((p->tint >> 24) & 0xFF);

    p->fade[0] = p->look[0][0] - p->look[1][0];
    p->fade[1] = p->look[0][1] - p->look[1][1];
    p->fade[2] = p->look[0][2] - p->look[1][2];
    p->fade[3] = p->look[0][3] - p->look[1][3];
    p->fade[0] = p->fade[0] / (D_00635484 * p->fadeTime);
    p->fade[1] = p->fade[1] / (D_00635484 * p->fadeTime);
    p->fade[2] = p->fade[2] / (D_00635484 * p->fadeTime);
    p->fade[3] = p->fade[3] / (D_00635484 * p->fadeTime);
    p->started = 1;
}

static inline bool SlideDone(Panel *p, s32 k)
{
    bool done = false;
    if (func_00258D10(p, p->place[k].q) || p->slideTime[k] == 0.0f)
        done = true;
    return done;
}

static inline void StartSwing(Panel *p, s32 k)
{
    Set(p->angle, 0.0f, 0.0f, 0.0f, 0.0f);
    p->speed[0] = 6.2831855f / D_00635484 * p->kick[k].v[0][0];
    p->speed[1] = 6.2831855f / D_00635484 * p->kick[k].v[0][1];
    Set(p->decay, 1.0f, 1.0f, 0.0f, 0.0f);
    p->rate.q = p->drag[k].v[0].q;
    Set(p->turn, 0.0f, 0.0f, 0.0f, 0.0f);
    p->time = 0.0f;
    p->started = 1;
}

static inline void NextState(Panel *p)
{
    p->started = 0;
    p->state++;
}

void func_002598DC(Panel *p)
{
    bool faded;

    switch (p->state) {
    case 0:
    case 3:
        break;
    case 1:
        if (!p->started)
            StartSlide(p, 0);
        func_002589D4(p, p->look[0].q);
        if (SlideDone(p, 0))
            NextState(p);
        break;
    case 2:
        if (!p->started)
            StartSwing(p, 0);
        faded = func_002589D4(p, p->look[0].q);
        if (func_00258E98(p, 0) && faded)
            NextState(p);
        break;
    case 4:
        if (!p->started)
            StartSlide(p, 1);
        func_002589D4(p, p->look[1].q);
        if (SlideDone(p, 1))
            NextState(p);
        break;
    case 5:
        if (!p->started)
            StartSwing(p, 1);
        faded = func_002589D4(p, p->look[1].q);
        if (func_00258E98(p, 1) && faded) {
            p->started = 0;
            p->state = 0;
        }
        break;
    }
}
}
