// Panel: advances one frame of the swing around place k; returns whether the swing has died out.
#include "common.h"

struct Vec4;
extern "C" u128 func_0044BD80(u128 v, s32 lane, f32 value); /* returns v with one lane replaced */

/* Proxy for one float of a vector. */
struct Lane {
    Vec4 *const v;
    const s32 i;
    Lane(Vec4 *p, s32 n) : v(p), i(n) {}
    operator f32() const;
    void operator=(f32 f) const;
};

struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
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
f32 func_0036DA14(f32 angle); /* sine */

/* matching device: abs.s through asm, since __builtin_fabsf is scheduled differently. */
static inline f32 Abs(f32 x)
{
    f32 r;
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline s32 BothZero(Vec4 &v)
{
    u8 r = 0;
    if (v[0] == 0.0f && v[1] == 0.0f)
        r = 1;
    return r != 0;
}

static inline f32 Sin(const Lane &angle)
{
    f32 a;
    /* matching device: same read as Lane::operator f32, with source and result tied to one register. */
    asm("sll %0,%1,0" : "=r"(a) : "0"(LaneBits(angle)));
    return func_0036DA14(a);
}

bool func_00258E98(Panel *p, s32 k)
{
    for (s32 i = 0; i < 2; i++) {
        if (p->dampedSwing[k]) {
            f32 step = 1.0f / (D_00635484 * p->rate[i]);
            p->decay[i] = p->decay[i] - step;
            if (p->decay[i] < 0.0f)
                p->decay[i] = 0.0f;
        }
        if (Abs(p->turn[i]) >= 3.1415927f) {
            p->turn[i] = p->turn[i] + p->speed[i];
            if (Abs(p->turn[i]) >= 6.2831855f) {
                p->speed[i] = p->speed[i] + 6.2831855f / D_00635484 * p->kick[k].v[2][i];
                if (p->dampedSwing[k])
                    p->rate[i] = p->rate[i] + p->drag[k].v[2][i];
                if (p->turn[i] > 0.0f)
                    p->turn[i] = p->turn[i] - 6.2831855f;
                else
                    p->turn[i] = p->turn[i] + 6.2831855f;
            }
        } else {
            p->turn[i] = p->turn[i] + p->speed[i];
            if (Abs(p->turn[i]) >= 3.1415927f) {
                p->speed[i] = p->speed[i] + 6.2831855f / D_00635484 * p->kick[k].v[1][i];
                if (p->dampedSwing[k])
                    p->rate[i] = p->rate[i] + p->drag[k].v[1][i];
            }
        }
    }
    if (p->timeLimit[k] != -1.0f) {
        p->time += D_00635488;
        if (p->timeLimit[k] < p->time) {
            p->decay[0] = 0.0f;
            p->decay[1] = 0.0f;
        }
    }
    bool stopped = BothZero(p->decay);
    p->angle[0] = p->angle[0] + p->speed[0];
    p->angle[1] = p->angle[1] + p->speed[1];
    if (k == 0) {
        p->posX = p->place[0][0] + Sin(p->angle[0]) * p->radius[0][0] * p->decay[0];
        p->posY = p->place[0][1] + Sin(p->angle[1]) * p->radius[0][1] * p->decay[1];
    } else {
        p->posX = p->place[1][0] + Sin(p->angle[0]) * p->radius[k][0] * p->decay[0];
        p->posY = p->place[1][1] + Sin(p->angle[1]) * p->radius[k][1] * p->decay[1];
    }
    return stopped;
}
}
