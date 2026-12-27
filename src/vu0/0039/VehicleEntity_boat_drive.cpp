/* Inferred from the four height queries and the forces applied at the two sides.
   matching device: use the VU0 register file for vector operations. */
#include "common.h"

typedef float V __attribute__((vector_size(16)));
typedef int W __attribute__((vector_size(16)));
typedef long long D __attribute__((vector_size(16)));

/* matching device: vf0 supplies the homogeneous coordinate. */
register V unit asm("vf0");

static inline V vec(f32 x, f32 y, f32 z, f32 w)
{
    V xy;
    V zw;
    /* matching device: pack the scalars from general registers. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (V)__builtin_mips5900_ppacw((W)zw, (W)xy);
}

/* matching device: the same helper with Y taken first. */
static inline V vecYX(f32 y, f32 x, f32 z, f32 w)
{
    return vec(x, y, z, w);
}

static inline f32 low(u128 v)
{
    f32 x;
    /* matching device: read the low word of the 128-bit register. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

struct Point;
struct Lane {
    Point *const p;
    const s32 index;
    Lane(Point *a, s32 i) : p(a), index(i) {}
    operator f32() const;
};
struct Point {
    V v;
    Lane operator[](s32 i) { return Lane(this, i); }
};
inline Lane::operator f32() const
{
    u128 t;
    /* matching device: rotate the selected lane into the low word. */
    asm ("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"((u128)p->v));
    return low(t);
}

static inline V scale(V v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

struct Matrix {
    V x, y, z, pos;
    V apply(V v, V w) const {
        V a = __builtin_mips5900_vmulbc(15, x, v, 1, x);
        a = __builtin_mips5900_vmaddbc(15, a, y, v, 2, a);
        a = __builtin_mips5900_vmaddbc(15, a, z, v, 4, a);
        return __builtin_mips5900_vmaddbc(15, a, pos, w, 8, pos);
    }
};

struct Body {
    u8 pad0[0x7C0];
    u8 rigid[0x10];
    V pos;
    u8 pad1[0x80];
    V velocity, pad2, spin;
    u8 pad3[0x30];
    f32 mass;
    u8 pad4[0x1C];
    Matrix world;
    V planes[6], points[4];
    u8 active;
    f32 left, right;
    u8 pad5[0x160];
    f32 height, thrust;
    s32 frame;
};

struct Surface { s32 type; f32 height; };
struct Control {
    u8 pad[16];
    Point stick;
    u8 pad2[0x38];
    s32 state, direction;
    u8 pad3[16];
};
struct Controls { u8 pad[16]; Control sides[2]; };

extern "C" {
extern Controls stickInputs;
/* matching device: the point is passed as a float vector here; the definition takes a u128. */
Surface *attrVolumes_find(V);
void RigidBody_addForceAt(void *, V, V);
/* matching device: the vectors are passed as float vectors here; the definition takes s128. */
void RigidBody_addTorqueAt(void *, V, V);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline V transform(Body *b, V p)
{
    V a = __builtin_mips5900_vmulbc(15, b->world.x, p, 1, p);
    a = __builtin_mips5900_vmaddbc(15, a, b->world.y, p, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, b->world.z, p, 4, a);
    return __builtin_mips5900_vmaddbc(15, a, b->world.pos, p, 8, p);
}

extern "C" void VehicleEntity_boat_drive(Body *b)
{
    b->spin = scale(b->spin, 0.97f);
    b->velocity = __builtin_mips5900_vmul(15, b->velocity, vec(0.98f, 0.95f, 0.98f, 0.0f), b->velocity);
    RigidBody_addForceAt(b->rigid, scale(vec(0.0f, -294.0f, 0.0f, 0.0f), b->mass), b->pos);
    V *next = b->points;
    for (s32 i = 0; i < 4; ++i) {
        Point p;
        /* matching device: keep the lane index in a variable. */
        s32 axis = 1;
        V v0 = *next++;
        V a = __builtin_mips5900_vmulbc(15, b->world.x, v0, 1, v0);
        a = __builtin_mips5900_vmaddbc(15, a, b->world.y, v0, 2, a);
        a = __builtin_mips5900_vmaddbc(15, a, b->world.z, v0, 4, a);
        p.v = __builtin_mips5900_vmaddbc(15, a, b->world.pos, unit, 8, v0);
        Surface *s = attrVolumes_find((V)p.v);
        if (!s || (u32)(s->type - 1u) >= 4)
            continue;
        f32 y = p[axis];
        f32 depth = (b->height = s->height) - y;
        V up = vec(0.0f, 1.0f, 0.0f, 0.0f);
        RigidBody_addForceAt(b->rigid, scale(up, depth * 100.0f), b->pos);
        u128 raw = (u128)p.v;
        f32 x = low(raw);
        f32 z = low((u128)__builtin_mips5900_pcpyud((D)raw, (D)(__int128_t)0));
        f32 u = (x - (s32)(x * 0.08333333f) * 12.0f) * 0.16666666f;
        f32 v = (x - (s32)(z * 0.08333333f) * 12.0f) * 0.16666666f;
        f32 wave = fastSin((u + b->frame * 0.016666666f) * 3.141592f);
        wave += fastCos((v + b->frame * 0.016666666f) * 3.141592f);
        depth += wave * 0.1f;
        RigidBody_addTorqueAt(b->rigid, scale(up, depth * 400.0f), (V)p.v);
    }
    if (b->active) {
        Controls *c = &stickInputs;
        Control *controls = c->sides;
        f32 l = 0.0f;
        if (c->sides[1].state >= 2) {
            l = (c->sides[1].direction * 2 - 1) * 2000.0f;
        } else {
            Point stick = c->sides[1].stick;
            f32 z = stick[2];
            if (z > 0.8f)
                l = -1200.0f;
            else if (z < -0.8f)
                l = 1200.0f;
        }
        if (l != 0.0f) {
            V p = vec(-10.0f, 0.0f, 0.0f, 1.0f);
            RigidBody_addTorqueAt(b->rigid, scale(b->world.z, l), transform(b, p));
            b->left = l * 0.0009999999f;
        } else {
            b->left = 0.0f;
        }
        f32 r = 0.0f;
        if (controls[0].state >= 2) {
            r = (controls[0].direction * 2 - 1) * -2000.0f;
        } else {
            Point stick = controls[0].stick;
            f32 z = stick[2];
            if (z > 0.8f)
                r = -1200.0f;
            else if (z < -0.8f)
                r = 1200.0f;
        }
        if (r != 0.0f) {
            V p = vec(10.0f, 0.0f, 0.0f, 1.0f);
            RigidBody_addTorqueAt(b->rigid, scale(b->world.z, r), transform(b, p));
            b->right = r * 0.0009999999f;
        } else {
            b->right = 0.0f;
        }
        if (l * r > 0.0f) {
            Matrix *m = &b->world;
            RigidBody_addForceAt(b->rigid, scale(b->world.z, (l + r) * b->thrust * 0.03f), b->pos);
            f32 limited = (l * r) <? 1440000.0f;
            Point local;
            local.v = vecYX(0.0f, 0.0f, l > 0.0f ? 10.0f : -10.0f, 1.0f);
            /* matching device: read the packed point back from the stack. */
            V offset = *(volatile V *)&local.v;
            RigidBody_addTorqueAt(b->rigid, scale(vec(0.0f, 0.0002f, 0.0f, 0.0f), limited), m->apply(offset, offset));
        }
    }
}
