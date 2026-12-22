#include "common.h"

/* Layout inferred from the image setup, position and color stores. */
struct Sprite {
    s32 id;
    u32 flags;
    f32 x, y, cx, cy;
    u8 pad18[0x30 - 0x18];
    f32 sx, sy, scaleX, scaleY, scaleZ;
    f32 ox, oy, rx, ry, rz;
    f32 pivotX, pivotY;
    u16 width, height;
    f32 u0, v0, u1, v1;
    u32 colors[4];
    u8 layer, mode;

    void tint(u32 c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
};

extern "C" {
Sprite *func_002886C0(s32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, u8);
s32 func_002885D8(s32, const char *);
s32 func_00288684(s32, const char *);
s32 func_0025B1E0(void *);
void func_0025B2AC(void *);
s32 func_0035E4E4(s32, u8);
s32 func_00370660(f32);
f32 func_0036DA14(f32);
f32 func_0036F4D4(void *);
extern u8 D_00698E48[];
extern s32 D_00649DC4;

extern Sprite *D_00649060[5];
extern f32 D_00649078[5];
extern s32 D_0073B83C, D_0073B840;
extern u8 D_0073B844;
extern f32 D_0073B848, D_0073B84C, D_0073B850, D_0073B854, D_0073B858;
extern s32 D_0073B85C, D_0073B860;
}

/* Inferred from the frame counters, phase changes and sprite transforms. */
#define frames D_0073B83C
#define elapsed D_0073B840
#define phase D_0073B844
#define centerX D_0073B848
#define progress D_0073B84C
#define tilt D_0073B850
#define angle D_0073B854
#define zoom D_0073B858
#define remaining D_0073B85C
#define duration D_0073B860
#define trail D_00649060

struct Title {
    u8 pad[0x760];
    s32 handle;
    u8 gap[0xA58 - 0x764];
    f32 offset, opacity;
    bool settled;
};

static inline f32 wrapAngle(f32 value)
{
    f32 q = value / 6.2831855f;
    /* matching device: convert to a word in the FPU without a register transfer. */
    asm("cvt.w.s %0,%1" : "=f"(q) : "f"(q));
    /* matching device: keep the conversion back to float separately schedulable. */
    asm("cvt.s.w %0,%1" : "=f"(q) : "f"(q));
    return value - q * 6.2831855f;
}

static inline f32 wave()
{
    return func_0036DA14(remaining * 3.1415927f / duration);
}

/* matching device: -mno-check-zero-division for the remainder by 300. */
extern "C" void func_002330FC(Title *self, void *step)
{
    switch (func_0025B1E0(step)) {
    case 0:
        frames = 0;
        elapsed = 0;
        self->offset = 1.0f;
        self->settled = 0;
        func_002885D8(3, "ui_title_logo");
        for (s32 i = 0; i < 5; ++i)
            trail[i] = NULL;
        func_0025B2AC(step);
        break;
    case 1:
        if (!func_0035E4E4(self->handle, 1))
            return;
        func_0025B2AC(step);
        /* fall through */
    case 2:
        if (func_0035E4E4(self->handle, 0)) {
            ++frames;
            ++elapsed;
        }
        break;
    }

#ifdef VERSION_SCPS_15096
    s32 start = func_00370660(0.33333331f);
#else
    s32 start = func_00370660(0.6666666f);
#endif
    if (elapsed < start)
        return;
    if (elapsed == start)
        phase = 0;
    if (self->settled && elapsed < func_00370660(3.333333f)) {
        elapsed = func_00370660(3.333333f);
        zoom = 1.0f;
        duration = remaining = func_00370660(0.16666666f);
        phase = 20;
        return;
    }

    f32 sx = 1.0f, sy = 1.0f;
    centerX = 0.5f;
    switch (phase) {
    case 0:
        progress = 0.0f;
        tilt = 0.0f;
        zoom = 0.0f;
        phase = 1;
        break;
    case 1:
        progress += 0.2f;
        if (progress >= 1.0f) {
            progress = 1.0f;
            angle = 0.0f;
            ++phase;
        }
        break;
    case 2: {
        f32 t = func_0036DA14(angle);
        sx += t * 0.02f;
        sy = 0.9f - t * 0.4f;
        angle += 0.52359873f;
        if (angle > 3.141592f) {
            sy = 1.0f;
            duration = remaining = func_00370660(0.49999997f);
            angle = 0.0f;
            ++phase;
        }
        break;
    }
    case 3:
        if (--remaining <= 0) {
            duration = remaining = func_00370660(0.41666663f);
#ifdef VERSION_SCPS_15096
            phase = 10;
#else
            phase = 99;
#endif
        } else {
            f32 t = func_0036DA14(angle) * ((f32)remaining / duration);
            sx += t * 0.03f;
            sy -= t * 0.05f;
            angle = wrapAngle(angle + 0.52359873f);
        }
        break;
    case 10:
        tilt = wave() * -0.34906581f;
        centerX += tilt * 0.06f;
        if (--remaining <= 0) {
            remaining = func_00370660(0.33333331f);
            ++phase;
        }
        break;
    case 11:
        tilt += 0.008726645f;
        if (--remaining <= 0) {
            duration = remaining = func_00370660(0.249999985f);
            ++phase;
        }
        break;
    case 12:
        tilt = wave() * 0.34906581f + 0.139626324f;
        centerX += tilt * 0.05f;
        progress += 0.01f;
        zoom += 0.03f;
        if (--remaining <= 0) {
            remaining = func_00370660(0.16666666f);
            ++phase;
        }
        break;
    case 13:
        tilt += -0.008726645f;
        if (--remaining <= 0) {
            duration = remaining = func_00370660(0.249999985f);
            ++phase;
        }
        break;
    case 14:
        tilt = wave() * -0.34906581f + -0.034906581f;
        centerX += tilt * 0.05f;
        progress += 0.02f;
        zoom += 0.06f;
        if (--remaining <= 0) {
            remaining = func_00370660(0.16666666f);
            ++phase;
        }
        break;
    case 15:
        tilt += 0.008726645f;
        if (--remaining <= 0) {
            duration = remaining = func_00370660(0.383333296f);
            ++phase;
        }
        break;
    case 16:
        tilt = wave() * 0.52359873f + 0.139626324f;
        centerX += tilt * 0.05f;
        progress += 0.04f;
        zoom += 0.15f;
        if (--remaining <= 0) {
            duration = remaining = func_00370660(0.33333331f);
            phase = 20;
        }
        break;
    case 20: {
        f32 t = (f32)remaining / duration;
        tilt *= 0.9f;
        zoom *= 0.8f;
        progress = 1.0f;
        sy = t * 0.6f + 0.1f;
        sx = 3.0f - 2.0f * t;
        if (--remaining <= 0) {
            duration = remaining = func_00370660(0.49999997f);
            phase = 30;
        }
        break;
    }
    case 30:
        if (--remaining <= 0) {
            phase = 99;
        } else {
            f32 t = (f32)remaining / duration;
            f32 a = func_0036DA14(angle) * t;
            f32 b = func_0036DA14(angle * 0.5f) * t;
            sx += a * 0.09f;
            sy -= a * 0.04f;
            centerX = 0.5f;
            progress = 1.0f;
            tilt = b * -0.08726645f;
            zoom = 0.0f;
            angle = wrapAngle(angle + 0.52359873f);
        }
        break;
    case 99:
        sx = sy = 1.0f;
        centerX = 0.5f;
        progress = 1.0f;
        tilt = 0.0f;
        zoom = 0.0f;
        self->settled = 1;
        elapsed = func_00370660(3.333333f);
        if (frames % 300 == 0 && func_0036F4D4(D_00698E48) < 0.4f) {
            duration = remaining = func_00370660(0.49999997f);
            phase = 30;
        }
        break;
    }

    f32 opacity = self->opacity;
    if (trail[4])
        func_00288BD4(trail[4], 9, 1);
    for (s32 i = 4; i > 0; --i)
        trail[i] = trail[i - 1];
    for (s32 i = 0; i < 5; ++i) {
        f32 alpha;
        if (phase >= 12 && phase <= 30)
            alpha = D_00649078[i];
        else
            alpha = i == 0 ? 128.0f : 0.0f;
        Sprite *s = trail[i];
        if (s)
            s->tint(((u32)(alpha * opacity) << 24) | 0x808080);
    }
    trail[0] = func_002886C0(3);
    func_00288AB0(trail[0], func_00288684(3, "ui_title_logo"), -1, -1);
    Sprite *s = trail[0];
    f32 zero = 0.0f;
    s->u0 = zero;
    s->v0 = zero;
    s->u1 = 0.995f;
    s->v1 = 0.995f;
    s->ox = 0.5f;
    s->oy = 0.6f;
    s->pivotX = 0.5f;
    s->pivotY = 0.6f;
    s->scaleX = sx + zoom;
#ifdef VERSION_SCPS_15096
    s->scaleY = sy + zoom;
#else
    s->scaleY = (sy + zoom) * D_00649DC4 * 0.002232142724f;
#endif
    s->scaleZ = 1.0f;
    f32 x = centerX - 0.5f;
#ifdef VERSION_SCPS_15096
    f32 y = 160.0f / D_00649DC4 + 0.5f - (1.0f - progress) * 0.5f - self->offset * 0.8f;
#else
    f32 y = D_00649DC4 * 0.00079719373f + 0.5f - (1.0f - progress) * 0.5f - self->offset * 0.8f;
#endif
    s->cx = x;
    s->cy = y;
    s->rx = zero;
    s->ry = zero;
    s->rz = tilt * 1.57079637f;
    s->tint(((u32)(opacity * 128.0f) << 24) | 0x808080);
    s->flags &= ~2;
    func_00288BD4(s, 0, 0);
}
