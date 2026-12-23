#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));

extern "C" s128 func_0044BD80(s128, s32, f32);

struct Point;
struct Lane {
    Point &p;
    s32 index;
    Lane(Point &p, s32 i) : p(p), index(i) {}
    operator f32() const;
    s128 operator=(f32 f) const;
};
struct Point {
    s128 q;
    Lane operator[](s32 i) { return Lane(*this, i); }
};

inline Lane::operator f32() const
{
    s128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(p.q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline s128 Lane::operator=(f32 f) const
{
    return p.q = func_0044BD80(p.q, index, f);
}

struct Name { s128 lo, hi; };
struct Hit { s128 point, normal; u8 gap20[12]; bool hit; };
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of func_00165578. */
struct Handle {
    s16 index, generation;
    Handle(const Handle &h) : index(h.index), generation(h.generation) {}
};
struct Settings { u8 pad[0x74]; f32 gravity; };

/* Field names follow the falling step: position, velocity, elapsed time and the greatest height. */
struct Object {
    u8 pad[0xF0];
    Point position;
    u8 gap100[0x20];
    f32 dt;
    u8 gap124[0xC];
    Point velocity;
    f32 time, height;
    u8 gap148[0x88];
    u8 sound[0x40];
};

extern "C" {
extern Settings *D_00631638;
Name Octaword_fromText(const char *);
Handle func_00165578(const Name &, s128);
Hit func_0029023C(s128, s128, Object *, s32, s32);
void func_0010CD14(void *);
void func_001043E8(Object *, s32, u8);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec scale(Vec v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

/* matching device: a single max.s leaves the vector sum ahead of the height's lane. */
static inline f32 larger(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

extern "C" void func_0048E500(Object *p)
{
    p->velocity[1] = p->velocity[1] + -D_00631638->gravity * p->dt;
    p->time += p->dt;
    p->height = larger(p->position[1], p->height);
    s128 from = p->position.q;
    s128 speed = p->velocity.q;
    Vec to = add((Vec)from, scale((Vec)speed, p->dt));
    Hit hit = func_0029023C(from, (s128)to, p, 0, 0);
    if (hit.hit) {
        p->position.q = hit.point;
        func_001043E8(p, 1, 1);
        func_00165578(Octaword_fromText("fx_bs1_DrgStoneLanding"), p->position.q);
        func_0010CD14(p->sound);
    } else {
        f32 dt = p->dt;
        Vec step = scale((Vec)p->velocity.q, dt);
        Vec moved = add((Vec)p->position.q, step);
        p->position.q = (s128)moved;
    }
}
