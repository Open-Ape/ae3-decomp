#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

typedef struct Param {
    v4si v;
    v4si v2;
} Param;

typedef struct Key {
    u128 a;
    u128 b;
} Key;

typedef struct Cfg {
    u8 b0;
    s32 i4;
    u8 b8;
    s32 iC;
} Cfg;

typedef struct Disp {
    u64 pmode;     /* 0x000 */
    u64 smode2;    /* 0x008 */
    u64 dispfb2;   /* 0x010 */
    u64 dispfb1;   /* 0x018 */
    u64 display2;  /* 0x020 */
    u64 display1;  /* 0x028 */
    u8 pad30[0x338 - 0x30];
    u64 u338;      /* 0x338 */
    u8 pad340[0x354 - 0x340];
    u8 u354;       /* 0x354 */
    s32 i358;      /* 0x358 */
    s32 i35C;      /* 0x35C */
#ifndef VERSION_SCPS_15096
    s32 i360;      /* 0x360 */
    s32 i364;      /* 0x364 */
    s32 i368;      /* 0x368 */
    s32 i36C;      /* 0x36C */
#endif
    u64 cnt;       /* 0x370 */
    _Bool u378;    /* 0x378 */
} Disp;

/* Timer counts for one frame. The Japanese version has them as constants. */
#ifdef VERSION_SCPS_15096
#define FRAME_WAIT(d) 2450000
#define FRAME_USUAL(d) 2400000
#define FRAME_LATE(d) 2600000
#define FRAME_MISSED(d) 2800000
#else
#define FRAME_WAIT(d) (d)->i360
#define FRAME_USUAL(d) (d)->i364
#define FRAME_LATE(d) (d)->i368
#define FRAME_MISSED(d) (d)->i36C
#endif

/* low word of a 128-bit value: sll x,x,0 */
static inline f32 GetXf(v4si v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline s32 GetXi(v4si v)
{
    s32 i;
    __asm__("sll %0,%1,0" : "=r"(i) : "r"(v));
    return i;
}

/* pminw on two ints (the builtin needs v4si, and no int->v4si conversion is free in C). */
static inline v4si PMinW(s32 a, s32 b)
{
    v4si r;
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

s64 GetTimerSystemTime(void);
s32 func_002716BC(void);
Cfg *func_00284224(void);
s32 func_0028469C(Disp *, s32, s32, s32, s32, u64, u8);
s32 Octaword_fromText(Key *, const char *);
s32 func_003714A0(Param *, s32, Key *);
void func_0051E6F0(Disp *, s64);
s32 sceGsSyncPath(s32, s32);
s32 sceGsSyncV(s32);

extern s64 D_0072D490;
extern s32 D_0072D498;
extern s64 D_0072D4A0;

void func_0051E198(Disp *d)
{
    Cfg *cfg;
    s64 now;
    s32 dt;
    s32 vs;
    s64 a1;
    s32 n;

    cfg = func_00284224();
    if (d->cnt != 0) {
        d->cnt++;
        if (!(d->cnt & 1)) {
            now = GetTimerSystemTime();
            goto end;
        }
    }
    {
        s32 id;
        Key key;
        Param p;
        v4si v;

        id = func_002716BC();
        Octaword_fromText(&key, "screen_displace");
        func_003714A0(&p, id, &key);
        v = p.v;
        func_0028469C(d, d->i358, d->i35C, (s32)(GetXf(v) * 10.1f), (s32)(GetXf(__builtin_mips5900_prot3w(v)) * 10.1f), d->u338, d->u354);
    }
    sceGsSyncPath(0, 0);
    now = GetTimerSystemTime();
    dt = (s32)(now - D_0072D490);
    if (dt > 20000000) {
        dt = FRAME_USUAL(d);
    }
    if (d->u378 != 0) {
        v4si r;
        r = PMinW(FRAME_WAIT(d), dt);
        d->u378 = 0;
        D_0072D498 = 0;
        dt = GetXi(r);
    }
    vs = 0;
    if (d->cnt == 0) {
        if (dt < FRAME_WAIT(d) * cfg->i4) {
            goto sync;
        }
        if (dt < FRAME_MISSED(d) * cfg->i4) {
            goto check;
        }
        if (cfg->b8 != 0) {
            d->cnt = 1;
            D_0072D498 = 0;
        }
    } else {
        if (dt < FRAME_LATE(d) * cfg->i4 && d->cnt > 0x32) {
            d->cnt = 0;
            D_0072D498 = 1;
        }
#ifdef VERSION_SCPS_15096
        if ((u64)(now - D_0072D4A0) < FRAME_USUAL(d) * 2) {
            goto sync;
        }
#else
        if ((s32)(now - D_0072D4A0) < FRAME_WAIT(d) * 2) {
            goto sync;
        }
#endif
check:
        if (cfg->b0 != 0) {
sync:
            vs = sceGsSyncV(0);
        }
    }
    if (cfg->b8 != 0) {
        n = D_0072D498;
        a1 = 0x80;
        if (n > 0) {
            if (n < 100 || dt < FRAME_USUAL(d)) {
                if (n < 200) {
                    D_0072D498 = n + 1;
                }
            } else if (n >= 6) {
                D_0072D498 = n - 5;
            } else {
                D_0072D498 = 6;
            }
            if (!(D_0072D498 & 1) && D_0072D498 < 200) {
                a1 = D_0072D498 * 0x68 / 200 + 0x18;
            }
        }
        func_0051E6F0(d, a1);
    } else {
        func_0051E6F0(d, 0x80);
    }
    {
        s32 mode = cfg->iC;
        if (mode == 2) {
            if (vs != 0) {
                sceGsSyncV(0);
            }
        } else if (mode == 1) {
            if (vs != mode) {
                sceGsSyncV(0);
            }
        }
    }
    *(volatile u64 *)0x12000000 = d->pmode;
    *(volatile u64 *)0x12000020 = d->smode2;
    *(volatile u64 *)0x12000090 = d->dispfb2;
    *(volatile u64 *)0x120000A0 = d->display2;
    *(volatile u64 *)0x12000070 = d->dispfb1;
    *(volatile u64 *)0x12000080 = d->display1;
    now = GetTimerSystemTime();
    D_0072D4A0 = now;
end:
    D_0072D490 = now;
}
