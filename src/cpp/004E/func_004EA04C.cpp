#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the two low words of the coordinate pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the last two scalar lanes before interleaving. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* Names inferred from the sprite setup and the four screenshot resources. */
struct Step;
struct Name { s128 a, b; };
struct Pad { u8 pad[16]; };
struct Sprite {
    s32 id, flags;
    f32 x, y, cx, cy;
    u8 pad18[0x30 - 0x18];
    f32 sx, sy;
    u8 pad38[0x64 - 0x38];
    f32 left, top, right, bottom;
    u32 colors[4];

    void tint(u32 c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
};
struct Demo {
    u8 pad0[0x238];
    f32 timer;
    s32 music;
    f32 volume;
    s32 index;
    s32 slot;
    Sprite *slides[4];
    s32 current;
    Sprite *title;
    u8 pad264[12];
    f32 angle, alpha, duration;
    u8 fading;
};

extern "C" {
extern Pad D_00699D38[];
extern f32 D_00635484, D_00635488;
/* matching device: weak binding keeps the conditional reload of the manager. */
extern void *D_006A5B08 __attribute__((weak));
s32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
void func_0025B844(Demo *);
void func_0026CCF0(f32);
void func_0026CD6C(f32);
s32 func_0026CC60();
bool func_00288498(s32, s32, s32);
s32 func_002885D8(s32, const char *);
Sprite *func_002886C0(s32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, u8);
void func_00288530(s32);
Name Octaword_fromText(const char *) throw();
s32 func_00362178(const Name &);
s32 func_00362A4C(const char *, bool);
void func_00362C94(s32);
void func_00362DA4(void *, f32);
f32 fastSin(f32);
s32 func_003704E8(s32);
s32 func_00370660(f32);
void *func_0038AA78(Pad *, s32);
void func_0038ADB4(void *);
s32 func_0038AE10(void *, s32, s32);
void func_0038B5C0(void *, s32, const char *, const char *, const Name &);
void func_0038B954(void *, s32, s32);
s32 func_0038BB5C(void *, s32);
void func_0038BC98(void *, s32, v4si);
void func_0038BC28(void *, s32, v4si);
s32 func_0038BBF0(void *, s32);
void func_0038B048(void *, s32);
void func_001E45A0(void *, s32);
f32 func_004EA74C(Demo *);
}

static inline void *manager()
{
    if (!D_006A5B08) {
        void *p = ::operator new(0x1000);
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    return D_006A5B08;
}

static inline Sprite *image(const char *name)
{
    /* matching device: save the resource key in s2 across sprite allocation. */
    register s32 key asm("s2") = func_002885D8(33, name);
    s32 id;
    /* matching device: end the register binding before the sprite fields are written. */
    asm("" : "=r"(id) : "0"(key) : "memory");
    /* matching device: keep the sprite in s1 while the loop offset occupies s0. */
    register Sprite *s asm("s1") = func_002886C0(33);
    s->sx = 0.5f;
    s->sy = 0.5f;
    s->cx = 0.5f;
    s->cy = 0.5f;
    func_00288AB0(s, id, -1, -1);
    /* matching device: constrain the initialized sprite through the setup call. */
    asm("" : "+r"(s));
    return s;
}

static inline void startFade(Demo *self)
{
    self->alpha = 0.0f;
    self->duration = 1.5f;
    self->fading = 1;
}

extern "C" void func_004EA04C(Demo *self, Step *step)
{
    Pad *pad = D_00699D38;
    switch (func_0025B1E0(step)) {
    case 0: {
        self->angle = 0.0f;
        func_0026CCF0(0.0f);
        func_00288498(33, 16, 32);
        Sprite *s = image("secret_demo_thank");
        s->left = 0.0f;
        s->top = 0.0f;
        s->right = 1.0f;
        s->bottom = 0.985f;
        s->tint(0x808080);
        s->flags &= ~2;
        func_00288BD4(s, 0, 1);
        self->title = s;
        const char *names[4] = {
            "secret_demo_sshot0", "secret_demo_sshot1", "secret_demo_sshot2", "secret_demo_sshot3"
        };
        for (s32 i = 0; i < 4; ++i) {
            s = image(names[i]);
            s->tint(0x808080);
            s->flags &= ~2;
            func_00288BD4(s, 1, 1);
            self->slides[i] = s;
        }
        void *mgr = manager();
        self->slot = func_0038AE10(mgr, 1, 33);
        func_0038B5C0(mgr, self->slot, "monitor", "sample_end", Octaword_fromText("default"));
        func_0038B954(mgr, self->slot, 0);
        func_001E45A0((void *)func_003704E8(func_0038BB5C(mgr, self->slot)), 0);
        func_0038BC98(mgr, self->slot, Vec4(0.078125f, 0.74999994f, 0.0f, 0.0f));
        func_0038BC28(mgr, self->slot, Vec4(0.625f, 0.625f, 0.0f, 1.0f));
        self->music = func_00362A4C("s_0", true);
        self->volume = 1.0f;
        func_0025B2AC(step);
        func_0025B208(step, 5, 0);
        self->timer = 6.5f;
        break;
    }
    case 1:
        self->timer -= D_00635488;
        if (func_0038BBF0(manager(), self->slot) || self->timer < 0.0f) {
            func_0038B048(manager(), self->slot);
            func_0025B2AC(step);
        }
        break;
    case 2:
        self->current = 0;
        func_00362C94(self->music);
        startFade(self);
        func_0025B2AC(step);
        break;
    case 3: {
        self->title->tint(0x80808080);
        func_004EA74C(self);
        f32 alpha = self->alpha * 128.0f;
        u32 color = 0x808080 + ((u32)alpha << 24);
        self->slides[self->current]->tint(color);
        s32 i = self->current;
        if (i > 0) {
            color = 0x808080 + ((u32)(128.0f - alpha) << 24);
            self->slides[i - 1]->tint(color);
        }
        self->timer = 5.0f;
        if (!self->fading) {
            if (++self->current < 4) {
                startFade(self);
                func_0025B208(step, 4, func_00370660(1.0f));
            } else {
                func_0025B284(step, 4);
            }
            break;
        }
    }
    /* fall through */
    case 4:
        self->timer -= D_00635488;
        if ((s32)func_0038AA78(pad, 0) == 5 || (s32)func_0038AA78(pad, 0) == 6 ||
            (s32)func_0038AA78(pad, 0) == 9 || self->timer < 0.0f) {
            if (self->timer >= 0.0f)
                func_00362178(Octaword_fromText("COM3_NSYS_OK"));
            func_0025B284(step, 8);
            func_0025B208(step, 6, 0);
        }
        break;
    case 5:
        func_0026CD6C(0.25f);
        func_0025B284(step, 7);
        break;
    case 6:
        func_0026CCF0(1.0f);
        func_0025B284(step, 7);
        break;
    case 7:
        if (!func_0026CC60()) {
            func_0025B2E0(step);
        } else {
            self->volume -= D_00635488;
            func_00362DA4((void *)self->music, self->volume >? 0.0f);
        }
        break;
    case 8:
        func_00288530(33);
        func_0025B844(self);
        return;
    }
    Sprite *title = self->title;
    self->angle += 3.1415927f / D_00635484;
    f32 offset = fastSin(self->angle) * 8.0f;
    title->x = 0.0f;
    title->y = offset;
}
