#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations and the unit in vf0. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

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
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of func_00165518. */
struct Handle {
    s16 index, generation;
    Handle(const Handle &h) : index(h.index), generation(h.generation) {}
};
struct Settings { u8 pad[0xA8]; f32 length; u8 gapAC[4]; f32 fall; };

/* Field names follow the step: start point, position, velocity and the shot's owner. */
struct boss_FireBall {
    u8 pad[0x30];
    Point origin;
    u8 gap40[0xB0];
    Point position;
    u8 gap100[0x20];
    f32 dt;
    u8 gap124[0xC];
    Point velocity;
    void *owner;
    u8 gap144[0x32C];
    u8 sound[0x40];
};

extern "C" {
extern Settings *D_00631638;
Name Octaword_fromText(const char *);
Handle func_00165518(const Name &, s128, s128);
void func_002903B8(Hit *, s128, s128, void *, s32, s32, f32);
void func_0010CD14(void *);
void Entity_kill(boss_FireBall *);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec scale(Vec v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

static inline f32 height(Point point)
{
    return point[1];
}

/* The effect is three times its normal size on each axis. */
static inline s128 effectSize()
{
    f32 zero = 0.0f;
    f32 size = 3.0f;
    s128 xy;
    /* matching device: pack the x and y lanes from one operand, which keeps the zero lane load ahead of it. */
    asm("ppacw %0,%1,%1" : "=r"(xy) : "r"(size));
    s128 zw = m2c_ee_ppacw_bits(zero, size);
    return m2c_ee_ppacw(zw, xy);
}

static inline void burst(boss_FireBall *p, const char *name)
{
    func_00165518(Octaword_fromText(name), p->position.q, effectSize());
}

extern "C" void boss_FireBall_doUpdate(boss_FireBall *p)
{
    p->velocity[1] = p->velocity[1] + -D_00631638->fall * p->dt;
    Point &position = p->position;
    s128 from = position.q;
    s128 speed = p->velocity.q;
    Vec moved = add((Vec)from, scale((Vec)speed, p->dt));
    position.q = (s128)moved;
    Hit hit;
    func_002903B8(&hit, from, (s128)moved, p->owner, 0, 0, D_00631638->length);
    if (hit.hit) {
        if (p->position[1] < 10.0f)
            burst(p, "fx_bs1_DrgFireExp");
        else
            burst(p, "fx_bs1_DrgFireAtari");
        func_0010CD14(p->sound);
        Entity_kill(p);
    } else if (height(p->origin) <= -2000.0f) {
        Entity_kill(p);
    }
}
