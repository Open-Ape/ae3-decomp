/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic on VU0. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Vec4;
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};
struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};
inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Name { s128 part[2]; };
struct Hit { u128 point, normal; u8 gap[12]; bool hit; };
struct Lane { u128 *v; s32 index; };
struct Motion { f32 y, end, duration, start, height, speed; };

/* The thrown object: the same launch fields as in func_0044C618 and func_0044C7E4. */
struct Thrown {
    u8 pad[0xF0];
    u128 pos;
    u8 gap100[0x30];
    u128 dest, start;
    u8 gap150[8];
    f32 initial;
    u8 gap15C[0x84];
    bool scatter;
    u8 gap1E1[0x1F];
    f32 height, duration;
    u8 gap208[0x378];
    Motion motion;
    u8 gap598[8];
    u128 velocity;
};

/* Inferred from the held object name, the position and the launch effect. */
struct Boss {
#ifdef VERSION_SCPS_15096
    u8 pad[0xF0];
#else
    u8 pad[0x100];
#endif
    u128 position;
#ifdef VERSION_SCPS_15096
    u8 gap110[0xF0];
#else
    u8 gap110[0x110];
#endif
    Name held;
    u8 gap240[0x1700];
    u8 effect[4];
};

extern "C" {
void func_001043E8(Thrown *, s32, s32);
s32 func_001044D0();
s32 func_00105C74(s32, s32, f32);
void func_00105E98(Motion *, s32);
f32 func_001062DC(u128);
u128 func_00108830();
void func_0010CD14(void *);
Thrown *entities_find_0020B130(Name *);
Hit func_0029023C(u128, u128, void *, s32, s32);
u128 func_00359D08();
s32 func_004496A8(Boss *);
u128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
void func_0044BDCC(Lane *, u128 *, s32);
void func_0044BEC0(Hit *);
}

/* matching device: pack the scalar lanes without a memory round trip, with the low pair held in t7. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    register v4si xy asm("t7");
    v4si zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}
static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 AddB(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)b); }
static inline u128 Sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (v4sf)v, f, (v4sf)v); }

/* Launch from start towards dest, as func_0044C618 does.
   matching device: always_inline, because the body is over the size limit. */
static inline void Throw(Thrown *p) __attribute__((always_inline));
static inline void Throw(Thrown *p)
{
    u128 start = p->start;
    p->pos = start;
    Motion *motion = &p->motion;
    p->motion.end = 0.0f;
    p->motion.height = p->height;
    p->motion.start = p->initial;
    Lane source = { &p->start, 1 };
    p->motion.y = func_0044BD5C(start, source.index);
    p->motion.duration = p->duration;
    func_00105E98(motion, 2);
    p->velocity = Scale(Sub(p->dest, p->start), 1.0f / p->motion.duration);
    Lane lane;
    func_0044BDCC(&lane, &p->velocity, 1);
    s32 index = lane.index;
    u128 *velocity = lane.v;
    *velocity = func_0044BD80(*velocity, index, p->motion.speed);
    func_001043E8(p, 2, 1);
}

/* Throw the held object at the player, near the player or near the boss, depending on the distance,
   the line of sight and whether the player stands on an open cell. */
extern "C" void func_00448D58(Boss *p)
{
    Name name;
    /* matching device: copy the first half of the name through t7. */
    register s128 first asm("t7") = p->held.part[0];
    s128 second = p->held.part[1];
    name.part[0] = first;
    name.part[1] = second;
    Thrown *o = entities_find_0020B130(&name);
    if (!o)
        return;
    /* matching device: hold the end point in s0 until the query. */
    register u128 to asm("s0") = func_00108830();
    to = AddB(to, func_0044BD3C(0.0f, 10.0f, 0.0f, 0.0f));
    /* matching device: keep the sum in s0 before it is copied to the argument. */
    asm("" : "+r"(to));
    Hit hit = func_0029023C(AddB(p->position, Pack(0.0f, 10.0f, 0.0f, 0.0f)), to, 0, 0, 0);
    s32 blocked = hit.hit;
    func_0044BEC0(&hit);
    s32 seen = blocked ^ 1;
    s32 mode = func_004496A8(p);
    u8 clear = seen;
    Vec4 player = func_00108830();
    s32 x = func_00105C74(func_001044D0(), 0, player[0]);
    s32 z = func_00105C74(func_001044D0(), 1, player[2]);
    f32 distance = func_001062DC(p->position);
    bool openX = x & 1;
    bool openZ = z & 1;
    bool open = player[1] > 50.0f && openX && openZ;
    f32 height = 100.0f;
    u128 dest;
    if (distance > 600.0f) {
        height = 200.0f;
        if (clear)
            dest = Add(func_00108830(), Scale(func_00359D08(), 30.0f));
        else if (open)
            dest = func_00108830();
        else
            return;
    } else if (distance > 200.0f) {
        if (open) {
            dest = func_00108830();
        } else {
            height = 50.0f;
            dest = Add(func_00108830(), Scale(func_00359D08(), 30.0f));
        }
    } else if (open) {
        dest = func_00108830();
    } else {
        height = 30.0f;
        if (!clear)
            return;
        if (mode == 3)
            dest = Add(p->position, Scale(func_00359D08(), 10.0f));
        else
            dest = func_00108830();
    }
    if (o->scatter)
        height = 120.0f;
    o->dest = dest;
    o->initial = height;
    Throw(o);
    func_0010CD14(p->effect);
}
