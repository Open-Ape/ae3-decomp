#include "common.h"

typedef struct Handle {
    s32 v;
    s32 pad[2];
} Handle;

typedef struct Args {
    s32 f0;
    Handle *f4;
    s32 f8;
    s32 pad[5];
} Args;

typedef struct Ctx {
    u8 pad[0x38];
    void *f38;
} Ctx;

/* A color: 8 bits for each part in one word; in the Japanese version the 64 bits of a GS register. */
#ifdef VERSION_SCPS_15096
typedef u64 Color;
#else
typedef u32 Color;
#endif

typedef struct Sprite {
    s32 type;     /* 0x00 */
    s32 id;       /* 0x04 */
    u8 pad8[8];
    f32 x;        /* 0x10 */
    f32 y;        /* 0x14 */
    f32 w;        /* 0x18 */
    f32 h;        /* 0x1C */
    f32 sx;       /* 0x20 */
    f32 sy;       /* 0x24 */
    s32 z;        /* 0x28 */
    Color color;  /* 0x2C */
    u16 mode;     /* 0x30 */
    u8 center;    /* 0x32 */
} Sprite;

typedef struct Effect {
    u64 color;    /* 0x00 */
    u8 on;        /* 0x08 */
    u64 alpha;    /* 0x10 */
    f32 dx;       /* 0x18 */
    f32 dy;       /* 0x1C */
} Effect;

typedef struct Grid {
    u8 pad[0x141C];
    s32 tex;
} Grid;

typedef struct Self {
    Grid *grid;
} Self;

extern u8 D_006354F6;
extern void *D_0063F970;
extern s32 D_0063F8DC;
extern Ctx *D_00649434;
extern s32 D_00649DC4;

s32 func_001DEDB8(Grid *, Sprite *, s32);
void *func_001DE4FC(void);
s32 func_001DE508(void *, s32);
s32 func_001DF020(s32, s32 *);
s32 func_001DEED8(s32, s32 *, s32);
s32 func_001ED2B0(void);
Effect *func_001ED15C(void *, s32, s32 *);
u64 func_001ED144(Effect *, u64);
void func_003AFC08(Args *);
s32 func_003B7A00(void *, Args *);
s32 func_003B76D0(void *, s32);
u32 func_003B7740(void *, f32);
void *func_003AFE58(void *, s32, u64);
void *func_003AFE00(void *, u64);
u64 func_003AFB68(s32, s32);
u64 func_003B11D0(s32, s32, s32, s32, f32);
u64 func_003B1248(s32, s32, s32);
u64 func_003B1230(s32, s32);
void *func_003B0AA8(void *, u64, u64, u64, u64, u64);
s32 func_003B7798(void *, void *);

static inline u8 isSpecial(void *mgr, u16 id)
{
    return (u32)(id - 0xFFEB) < 4;
}

static inline f32 getW(Sprite *s)
{
    return s->w * s->sx;
}

static inline f32 getH(Sprite *s)
{
    return s->h * s->sy;
}

static inline u8 isMode3(Sprite *s)
{
    return s->mode == 3;
}

static inline Effect *getFx(void *m, s32 type, s32 *n)
{
    return func_001ED15C(m, type, n);
}

void func_001DF43C(Self *self, Sprite *spr, s32 arg2)
{
    s32 uv[4];
    Handle h;
    Args a;
    s32 count;
    s32 special;
    s32 grid;
    s32 tex;
    void *m;
    void *pkt;
    s32 i;
    Effect *fx;
    u64 col;
    u64 color;
    u64 alpha;
    u64 hi;
    s32 base;
    f32 ox;
    f32 w;
    f32 hgt;
    s32 x;
    s32 y;
    s32 wi;
    s32 iy;
    s32 ofs;
    s32 hi16;
    u64 xyz0;
    u64 xyz1;
    u64 uv0;
    u64 uv1;
    /* Sprites outside the screen are skipped; the Japanese version allows more room above and below. */
#ifdef VERSION_SCPS_15096
    if (D_006354F6) return;
    if (spr->y > 490.0f) return;
    if (spr->y < -64.0f) return;
    f32 px = spr->x;
#else
    f32 px = spr->x;
    if (D_006354F6) return;
    if (spr->y > 480.0f) return;
    if (spr->y < -32.0f) return;
#endif
    if (px >= 513.0f) return;
    if (px < -64.0f) return;
    special = 0;
    grid = func_001DEDB8(self->grid, spr, arg2);
    if (isSpecial(func_001DE4FC(), spr->id)) {
        special = 1;
        tex = func_001DE508(func_001DE4FC(), spr->id);
        func_001DF020(grid, uv);
    } else {
        tex = self->grid->tex;
        func_001DEED8(grid, uv, spr->id);
    }
    h.v = tex;
    m = D_00649434->f38;
    func_003AFC08(&a);
    a.f4 = &h;
    a.f8 = 1;
    D_0063F8DC = func_003B7A00(m, &a);
    func_003B76D0(m, D_0063F8DC);
    count = 0;
#ifndef VERSION_SCPS_15096
    if (D_0063F970 == 0) {
        func_001ED2B0();
    }
#endif
    if (spr->mode == 3) {
        fx = getFx(D_0063F970, 3, &count);
    } else {
        fx = getFx(D_0063F970, spr->type, &count);
    }
    pkt = func_003B7740(m, 0.0f);
#ifndef VERSION_SCPS_15096
    /* The later versions set the test register only here and draw a special sprite once, without its color. */
    pkt = func_003AFE58(pkt, 0x47, 0x3000D);
    if (special) count = 1;
#endif
    for (i = 0; i < count; i++) {
        col = spr->color;
        hi = col & 0xFF000000;
        if (spr->mode == 3) {
            alpha = fx->alpha;
        } else {
            alpha = fx->alpha;
            col = func_001ED144(fx, col);
        }
        col &= ~(u64)0xFF000000;
        col |= hi;
#ifdef VERSION_SCPS_15096
        pkt = func_003AFE58(pkt, 0x47, 0x3000D);
        if (special) {
            pkt = func_003AFE58(pkt, 0x42, 0x44);
        } else {
            pkt = func_003AFE58(pkt, 0x42, alpha);
        }
#else
        if (special) {
            pkt = func_003AFE58(pkt, 0x42, 0xA);
            col = func_003B11D0(0x80, 0x80, 0x80, 0x80, 1.0f);
        } else {
            pkt = func_003AFE58(pkt, 0x42, alpha);
        }
#endif
        pkt = func_003AFE00(pkt, func_003AFB68(D_0063F8DC, 0));
        ofs = 0x800 - D_00649DC4 / 2;
        if (special) {
            spr->h = spr->w = 21.0f;
        }
        ox = spr->center ? -spr->w * 0.5f : 0.0f;
        w = spr->w * spr->sx;
        hgt = *(volatile f32 *)&spr->h * spr->sy;
        x = (s32)((spr->x - (w - *(volatile f32 *)&spr->w) * 0.5f + fx->dx + ox) * 16.0f);
        iy = (s32)((spr->y - (hgt - spr->h) * 0.5f + fx->dy) * 16.0f);
        wi = (s32)(w * 16.0f);
        hi16 = (s32)(hgt * 16.0f);
        fx++;
        pkt = func_003AFE58(pkt, 8, 0x7F8007F800AULL);
        x += 0x7000;
        y = (ofs << 4) + iy;
        xyz0 = func_003B1248(x, y, spr->z);
        x += wi;
        y += hi16;
        xyz1 = func_003B1248(x, y, spr->z);
        uv0 = func_003B1230(uv[0], uv[1]);
        uv1 = func_003B1230(uv[2], uv[3]);
        pkt = func_003B0AA8(pkt, xyz0, xyz1, uv0, uv1, col);
    }
    func_003B7798(m, pkt);
}
