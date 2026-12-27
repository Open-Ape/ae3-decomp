#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((mode(V4SI)));
typedef long v2di __attribute__((mode(V2DI)));

/* low word of a 128-bit value as float (the game's sll x,x,0 helper) */
static inline f32 GetX(u128 v) {
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetZ(u128 v) {
    return GetX((u128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0));
}

typedef struct Obj Obj;
typedef struct {
    u8 pad[0xA0];
    void (*start)(Obj *, void *);
    void (*step)(Obj *);
    u8 pad2[0xB0 - 0xA8];
} Mode;

struct Obj {
    u8 pad0[0xE0];
    u8 fE0[0x10];
    s32 fF0;
    s32 fF4;
    s32 fF8[5];
    u8 pad10C[0x118 - 0x10C];
    u16 state;
    u16 pad11A;
    s32 time;
    s32 count;
    s32 flags;
    s32 f128;
    s32 sub;
    s32 mode;
    f32 x;
    f32 z;
    f32 u;
    f32 v;
    f32 du;
    f32 dv;
};

extern u128 D_00649750;
extern Mode D_00740F30[];
extern s128 D_00740E30[][4];

f32 fastCos(f32);
f32 fastSin(f32);
void mgsTitleScreen_drawBackground(s32, void *, s32, void *, s32, f32, f32, f32, f32);
void Puppet_preDraw(s32);
void Puppet_update(s32);

/* matching device: load the count after the float arguments (retail puts it in the jal delay slot) */
static inline s32 Count(Obj *o) {
    s32 n;
    __asm__("lw %0,0x120(%1)" : "=r"(n) : "r"(o), "m"(o->count));
    return n;
}

/* Moves the background and leads through the eleven dances: each fades in, runs for 600 frames, fades out and is
 * followed by a pause of 600 frames. */
void mgsTitleScreen_updateDances(Obj *self) {
    u128 d = D_00649750;
    f32 c = GetZ(d);
    f32 s = GetX(d);
    Mode *m = &D_00740F30[self->mode];
    s32 i;
    f32 len;

    if (c == 0.0f && s == 0.0f) {
        f32 a = (f32)self->time;
        a *= 0.000872664561f;
        a += a;
        a -= 3.14159274f;
        c = fastCos(a);
        s = fastSin(a);
    }
    len = c * c + s * s;
    self->x = (c * 0.314159274f - self->x) * 0.003f + self->x;
    self->z = (s * 0.314159274f - self->z) * 0.003f + self->z;
    if (len > 0.2f) {
        self->du = (-s - self->du) * 0.003f + self->du;
        self->dv = (-c - self->dv) * 0.003f + self->dv;
    }
    self->u += self->du * 0.002f;
    self->v += self->dv * 0.002f;
    if (self->u < 0.0f) {
        self->u += 1.0f;
    } else if (self->u > 1.0f) {
        self->u -= 1.0f;
    }
    if (self->v < 0.0f) {
        self->v += 1.0f;
    } else if (self->v > 1.0f) {
        self->v -= 1.0f;
    }
    switch (self->state) {
    case 0:
        m->start(self, m);
        mgsTitleScreen_drawBackground(self->flags, self->fE0, 0, D_00740E30[self->sub], self->sub, self->x, self->z, self->u, self->v);
        self->count = 1;
        self->state++;
        break;
    case 1:
        m->step(self);
        mgsTitleScreen_drawBackground(self->flags | 2, self->fE0, Count(self), D_00740E30[self->sub], self->sub, self->x, self->z, self->u, self->v);
        self->count += 2;
        if (self->count >= 0x80) {
            self->count = 0;
            self->state++;
        }
        break;
    case 2:
        m->step(self);
        mgsTitleScreen_drawBackground(self->flags | 2, self->fE0, 0x80, D_00740E30[self->sub], self->sub, self->x, self->z, self->u, self->v);
        self->count++;
        if (self->count >= 600) {
            self->count = 0x80;
            self->state++;
        }
        break;
    case 3:
        m->step(self);
        mgsTitleScreen_drawBackground(self->flags | 2, self->fE0, Count(self), D_00740E30[self->sub], self->sub, self->x, self->z, self->u, self->v);
        self->count -= 2;
        if (self->count <= 0) {
            self->count = 0;
            self->state++;
        }
        break;
    case 4:
        mgsTitleScreen_drawBackground(self->flags, self->fE0, 0, D_00740E30[self->sub], self->sub, self->x, self->z, self->u, self->v);
        self->count++;
        if (self->count >= 600) {
            self->state = 0;
            self->mode++;
            if (self->mode == 11) {
                self->mode = 0;
            }
        }
        break;
    }
    Puppet_preDraw(self->fF0);
    Puppet_update(self->fF0);
    Puppet_preDraw(self->fF4);
    Puppet_update(self->fF4);
    {
        Obj *p = self;
        for (i = 4; i >= 0; i--) {
            Puppet_preDraw(p->fF8[0]);
            Puppet_update(p->fF8[0]);
            p = (Obj *)((u8 *)p + 4);
        }
    }
    self->time++;
    if (self->time == 3600) {
        self->time = 0;
    }
}
