#include "common.h"

/* Fields inferred from the animation table lookups and the bullet effect call. */
struct ClipTable {
    u8 pad[0x38];
    void **clip;
    s32 count;

    void *get(s32 i) const { return i < count ? clip[i] : 0; }
};
struct Gun {
    u8 pad[4];
    void *owner;
    u8 pad8[8];
    void *model;
    ClipTable *clips;
    u8 pad18[0x3F0 - 0x18];
    s32 kind;
    u8 pad3F4[4];
    f32 timer, interval;
    u8 component[0xD0];
};
struct Name { s128 lo, hi; };
/* matching device: -mvu0-use-vf1-vf31 enables the direction transform. */
typedef float Vec __attribute__((vector_size(16)));
struct Matrix { Vec x, y, z; s128 pos; };

static inline Vec Backward(const Matrix &m)
{
    /* matching device: vf0 supplies the zero and one lanes of the Z axis. */
    register Vec base asm("vf0");
    Vec axis = __builtin_mips5900_vsub(11, base, base, axis);
    axis = __builtin_mips5900_vaddbc(4, base, base, 8, axis);
    Vec v = __builtin_mips5900_vsub(15, base, base, v);
    v = __builtin_mips5900_vsub(15, v, axis, v);
    Vec acc = __builtin_mips5900_vmulbc(15, m.x, v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.y, v, 2, v);
    return __builtin_mips5900_vmaddbc(15, acc, m.z, v, 4, v);
}

extern "C" {
extern f32 D_00635488;
extern const Name D_006D5E60, D_00735320;
extern const char D_006D5E80[], D_006D5E98[];
void func_00276DF4(void *, void *, s32, s32);
Matrix func_00277E6C(void *, const Name *);
void BulletEntity_006AEAB8_create(Name *, const char *, s128, Vec, void *);
void func_002782E0(void *);
void func_001B9144(Gun *, s32);
void func_0017D92C(void *);

s32 func_001B8E04(Gun *self)
{
    self->timer -= D_00635488;
    if (self->timer <= 2.0f) {
        func_00276DF4(self->model, self->clips->get(7), 0, 0);
        self->interval -= D_00635488;
        if (self->interval <= 0.0f) {
            Matrix m = func_00277E6C(self->model, &D_00735320);
            /* matching device: --param max-pending-list-length=2 (build.flags) orders the high store first;
               the low half is pinned to t6 so the address of the constant gets t5. */
            Name bullet;
            register s128 lo asm("t6") = D_006D5E60.lo;
            s128 hi = D_006D5E60.hi;
            s128 pos = m.pos;
            Vec dir = Backward(m);
            bullet.hi = hi;
            bullet.lo = lo;
            const char *effect = self->kind == 1 ? D_006D5E80 : D_006D5E98;
            BulletEntity_006AEAB8_create(&bullet, effect, pos, dir, self->owner);
            self->interval = 0.1f;
        }
        if (self->timer < 0.0f) {
            func_00276DF4(self->model, self->clips->get(2), 0, 0);
            self->timer = 5.0f;
            self->interval = 0.1f;
        }
    }
    func_002782E0(self->model);
    func_001B9144(self, 0);
    func_0017D92C(self->component);
    return 0;
}
}
