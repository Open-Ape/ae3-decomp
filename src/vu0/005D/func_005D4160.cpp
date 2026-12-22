#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: both 64-bit halves are packed to one mask; the test for all ones is written as in the retail code. */
static inline s32 equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

struct Name { s128 lo, hi; };
extern "C" s128 func_0044BD80(s128, s32, f32);

struct Lane {
    s128 *const vector;
    const s32 index;
    Lane(s128 *v, s32 i) : vector(v), index(i) {}
    operator f32() const
    {
        /* matching device: variable-lane read; the three nops belong to the retail sequence. */
        s128 t;
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(*vector));
        f32 f;
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
    void operator=(f32 value) const { s128 *v = vector; *v = func_0044BD80(*v, index, value); }
};

struct Child { u8 pad[0x140]; s32 active; };
struct Parent { u8 pad[0xFC]; Child *child; };
struct Self {
    u8 pad[0x90];
    Name name;
    u8 padB0[0x60];
    s128 vec;
    u8 pad120[0x60];
    Parent *parent;
    u8 pad184[2], enabled, mode;
    f32 angle;
};
struct Loop { const void *vt; u32 pad[2]; };

extern "C" {
extern const char D_00717CD0[];
extern const u8 D_006B4C98[];
extern f32 D_00635488;
Name func_0035AB88(const char *);
void *func_0025F0CC();
s32 func_0023CAA4(Child *, s32);
f32 func_0023CAC8(Child *, s32);
void func_0025F3DC(void *, s32, Loop *, f32, f32);
void func_0023C8D0(Child *, u8, s32, f32);
f32 func_0036DA14(f32);
void func_0023CF94(Child *);
}
/* matching device: the wrapper fixes the order in which the arguments are evaluated. */
static inline void play(void *t, s32 id, Loop *l, f32 a, f32 b) { func_0025F3DC(t, id, l, a, b); }
extern "C" {
void func_005D4160(Self *self)
{
    const Name &key = func_0035AB88(D_00717CD0);
    s32 match = equal(self->name.lo, key.lo) && equal(self->name.hi, key.hi);
    if ((u8)match) {
        Child *child = self->parent->child;
        Loop loop;
        loop.vt = D_006B4C98;
        f32 step = D_00635488;
        void *ctx = func_0025F0CC();
        s32 id = func_0023CAA4(child, 0);
        play(ctx, id, &loop, func_0023CAC8(child, 0), step);
        func_0023C8D0(child, 1, 0, D_00635488);
        Lane(&self->vec, 2) = Lane(&self->vec, 2) + func_0036DA14(self->angle);
        self->angle += 0.01f;
    }
    if (self->enabled)
        func_0023C8D0(self->parent->child, self->mode, 0, D_00635488);
    Child *child = self->parent->child;
    if (child->active)
        func_0023CF94(child);
}
}
