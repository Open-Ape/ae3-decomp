/* Finds the first marked object ahead of the camera, runs the hold timer and passes the chosen settings on. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

/* Each name is compared as two groups of four words. */
static inline s32 equalHalf(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    u128 lo, hi;
    bool operator==(const Name &n) const { return equalHalf(lo, n.lo) && equalHalf(hi, n.hi); }
};

struct Part {
    struct VTable { void *slot0; const Name *(*name)(Part *); } *vt;
};
struct Target {
    struct VTable { void *slot0, *slot4; Part *(*find)(Target *, s128); } *vt;
};
struct Entry { Target *target; s32 part; };
struct List { Entry *items; s32 count; u8 active; };

/* The two waits and the lens values are inferred from the timer and from the copies. */
struct Settings {
    u8 pad00[0x30];
    f32 nearZ, farZ, idle, held, width, height, angle, x, y;
};
struct Watcher {
    u8 pad00[0xC];
    Settings *settings;
    f32 timer, wait;
};
struct Lens {
    f32 angle, x, y, wait, width, height;
    u32 flags;
    f32 nearZ, farZ;

    void setCenter(f32 cx, f32 cy) { x = cx; y = cy; }
    void setSize(f32 w, f32 h) { width = w; height = h; }
};
struct Owner { u8 pad00[0x204]; Lens lens; };

extern "C" {
extern f32 D_00635488;
extern const s128 D_006D56D0;
extern const Name D_006D63F0;
s128 func_0020BC18();
s128 func_0020BC24();
/* matching device: this caller passes two whole vectors and a float radius; the definition is written with integers. */
void func_0028565C(List *, s128, s128, f32, void *, s32);
void func_0044BE94(List *);
}

static inline f32 getY(s128 v)
{
    f32 f;
    /* matching device: read the rotated lane as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(m2c_ee_prot3w(v)));
    return f;
}

/* Puts the first point at the height of the second. */
static inline s128 levelWith(s128 v, s128 other)
{
    s128 hi = m2c_ee_pcpyud(v, v);
    /* matching device: interleave the new height without a memory round trip. */
    asm("pextlw %0,%1,%2" : "=r"(v) : "r"(getY(other)), "r"(v), "r"(hi));
    return m2c_ee_pcpyld(hi, v);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, v);
    return d;
}

extern "C" void func_004C5738(Watcher *self, Owner *owner)
{
    Lens *lens = &owner->lens;
    s128 target = func_0020BC18();
    s128 eye = func_0020BC24();
    s128 level = levelWith(target, eye);
    Vec from = (Vec)eye;
    Vec dir = normalized(__builtin_mips5900_vsub(15, (Vec)level, from, from));
    f32 reach = 15.0f;
    dir = __builtin_mips5900_vmulf(15, dir, reach, dir);
    List hits;
    func_0028565C(&hits, level, (s128)__builtin_mips5900_vadd(15, from, dir, from), reach, 0, 4);
    for (s32 i = 0; i < hits.count;) {
        Target *hit = hits.items[i++].target;
        Part *part = hit->vt->find(hit, D_006D56D0);
        Name key;
        if (part && *part->vt->name(part) == (key = D_006D63F0)) {
            self->timer = 1.0f;
            break;
        }
    }
    self->timer -= D_00635488;
    if (self->timer < 0.0f)
        self->timer = 0.0f;
    f32 &wait = self->wait;
    wait = self->timer != 0.0f ? self->settings->held : self->settings->idle;
    lens->flags &= ~0x10;
    lens->nearZ = self->settings->nearZ;
    lens->farZ = self->settings->farZ;
    lens->angle = self->settings->angle;
    lens->wait = self->wait;
    lens->setCenter(self->settings->x, self->settings->y);
    lens->setSize(self->settings->width, self->settings->height);
    func_0044BE94(&hits);
}
