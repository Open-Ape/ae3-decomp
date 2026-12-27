/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
// VehicleEntity_tank_drive: per-frame control of a tracked vehicle on a rigid body. Casts eight probes at the ground, pushes the
// body up and removes the velocity into the ground, damps spin and speed, then turns the two sticks into forces, the
// turret angle, the phase of both tracks and the engine sound level. Names are inferred from their use.
#include "common.h"

typedef float V __attribute__((vector_size(16)));
typedef int W __attribute__((vector_size(16)));
typedef long long D __attribute__((vector_size(16)));

/* matching device: vf0 supplies the homogeneous coordinate. */
register V unit asm("vf0");

static inline V vec(f32 x, f32 y, f32 z, f32 w)
{
    W xy;
    u128 zw;
    /* matching device: pack the scalar pairs without float conversion. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: keep the high pair in an integer quadword. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (V)__builtin_mips5900_ppacw((W)zw, xy);
}

static inline f32 low(V v)
{
    f32 x;
    /* matching device: read the low word without conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline V scale(V v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

struct Matrix { V x, y, z, pos; };
/* The w lane of the point is taken from v or from the unit vector. */
static inline V apply(V x, V y, V z, V pos, V v, V w)
{
    V a = __builtin_mips5900_vmulbc(15, x, v, 1, x);
    a = __builtin_mips5900_vmaddbc(15, a, y, v, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, z, v, 4, a);
    return __builtin_mips5900_vmaddbc(15, a, pos, w, 8, pos);
}

static inline V add(V a, V b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline V sub(V a, V b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline V mul(V a, V b) { return __builtin_mips5900_vmul(15, a, b, a); }
static inline V dot3(V a, V b)
{
    V d = mul(a, b);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}
static inline f32 dot(V a, V b) { return low(dot3(a, b)); }
static inline f32 length(V a) { return __builtin_sqrtf(dot(a, a)); }

static inline f32 hypot2(f32 x, f32 y) { return __builtin_sqrtf(y * y + x * x); }
static inline f32 absolute(f32 v)
{
    f32 r;
    /* matching device: keep the instruction where the expression is evaluated. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}
struct Pad { u8 pad[8]; f32 lx, ly, rx, ry; };
struct Name { s128 words[2]; };
struct Ray { V point; s128 normal; u8 pad[12]; u8 hit; };

extern "C" {
extern Pad pads_states;
extern f32 game_pictureTime;
void LineHit_construct(Ray *, V, V, void *, s32, s32);
void RigidBody_addForceAt(void *, V, V);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
void RigidBody_addTorqueAt(void *, V, V);
void Octaword_fromText(Name *, const char *);
}

/* Eight probes span the support points. Offsets follow the two input paths. */
struct Body {
    u8 pad0[0x5C], single;
    u8 pad1[0x763], rigid[0x10];
    V pos;
    u8 pad2[0x80];
    V velocity, pad3, spin;
    u8 pad4[0x30];
    f32 mass;
    u8 pad5[12];
    V probes[8];
    Matrix world;
    u8 pad6[0xA4], active;
    s32 gravity;
    u8 pad7[0x2C];
    f32 angle;
    u8 pad8[0x2C], left, right;
    u8 pad9[0x76];
    s32 channel;
    f32 phaseL, phaseR;
};

struct Point { V v; Point() {} };
struct Normal { s128 v; Normal() {} };

extern "C" {
extern const char D_0071FB28[];
void *getGameValues();
/* matching device: the definition uses other argument or result types; the register use is the same. */
s32 Variables_getNumber(void *, Name *);
void sound_setVolume(s32, s32);
}

static inline s32 volume(s32 x)
{
    /* matching device: clamp with the packed integer maximum and minimum, each followed by a sign extension. */
    s32 top = 127;
    asm("pmaxw %0,%1,%2" : "=r"(x) : "r"(x), "r"(0));
    /* matching device: the sign extension keeps the low word. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(x));
    /* matching device: the minimum shares its register with the upper limit. */
    asm("pminw %0,%1,%2" : "=r"(top) : "r"(x), "r"(top));
    /* matching device: the sign extension keeps the low word. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(top));
    return x;
}

extern "C" void VehicleEntity_tank_drive(Body *b, f32 dt)
{
    Pad *pad = &pads_states;
    bool hits[8];
    Point points[8];
    Normal normals[8];
    f32 depth[8];
    Ray ray;
    s32 ground = 0;
    f32 l = hypot2(pad->lx, pad->ly);
    f32 r = hypot2(pad->rx, pad->ry);
    bool idle = absolute(l) < 0.3f && absolute(r) < 0.3f;

    for (s32 i = 0; i < 8; ++i) {
        V probe = b->probes[i];
        V a = __builtin_mips5900_vmulbc(15, b->world.x, probe, 1, probe);
        a = __builtin_mips5900_vmaddbc(15, a, b->world.y, probe, 2, a);
        a = __builtin_mips5900_vmaddbc(15, a, b->world.z, probe, 4, a);
        /* matching device: loaded as an integer quadword, so the flag store below can move before it. */
        V p = __builtin_mips5900_vmaddbc(15, a, (V)*(s128 *)&b->world.pos, unit, 8, probe);
        hits[i] = 0;
        V top = add(p, vec(0.0f, 5.0f, 0.0f, 0.0f));
        V bottom = add(top, vec(0.0f, -10.0f, 0.0f, 0.0f));
        LineHit_construct(&ray, top, bottom, b, 0, 0);
        if (ray.hit) {
            hits[i] = 1;
            ground = 1;
            V contact = ray.point;
            points[i].v = contact;
            normals[i].v = ray.normal;
            depth[i] = length(sub(contact, bottom));
        } else {
            hits[i] = 0;
        }
    }
    for (s32 i = 0; i < 8; ++i) {
        if (!hits[i])
            continue;
        RigidBody_addTorqueAt(b->rigid, scale(scale(b->world.y, depth[i]), 50000.0f), points[i].v);
        V up = vec(0.0f, 1.0f, 0.0f, 0.0f);
        V force = scale(scale((V)normals[i].v, depth[i]), 100.0f);
        RigidBody_addForceAt(b->rigid, scale(up, dot(force, up)), b->pos);
        V n = (V)normals[i].v;
        b->velocity = sub(b->velocity, scale(scale(n, 1.0f), dot(n, b->velocity)));
    }

    if (ground)
        b->spin = mul(b->spin, vec(0.7f, 0.9f, 0.7f, 0.0f));
    else
        b->spin = mul(b->spin, vec(0.92f, 0.9f, 0.92f, 0.0f));
    if (b->active && ground && idle)
        b->spin = mul(b->spin, vec(1.0f, 0.1f, 1.0f, 0.0f));
    if (ground)
        b->velocity = mul(b->velocity, vec(0.85f, 0.95f, 0.85f, 0.0f));
    else
        b->velocity = scale(b->velocity, 0.999f);
    if (b->gravity > 0) {
        /* matching device: the mass is read before the weight vector is packed. */
        f32 mass = b->mass;
        RigidBody_addForceAt(b->rigid, scale(vec(0.0f, -294.0f, 0.0f, 0.0f), mass), b->pos);
    }
    if (b->active) {
        b->left = 0;
        b->right = 0;
        s32 level;
        if (b->single) {
            if (absolute(pad->lx) > 0.3f) {
                V p = vec(0.0f, 0.0f, 10.0f, 1.0f);
                RigidBody_addTorqueAt(b->rigid, scale(scale(b->world.x, 5000.0f), -pad->lx), apply(b->world.x, b->world.y, b->world.z, b->world.pos, p, p));
            }
            if (absolute(pad->ly) > 0.3f) {
#ifdef VERSION_SCPS_15096
                b->angle -= pad->ly * game_pictureTime * 0.62831837f;
#else
                void *manager = getGameValues();
                Name name;
                Octaword_fromText(&name, D_0071FB28);
                f32 sign = (u8)Variables_getNumber(manager, &name) ? -1.0f : 1.0f;
                b->angle -= sign * game_pictureTime * pad->ly * 0.62831837f;
#endif
                if (b->angle >= 0.5235987f)
                    b->angle = 0.5235987f;
                if (b->angle <= -1.0471973f)
                    b->angle = -1.0471973f;
            }
            level = 0;
        } else {
            if (pad->ly * pad->ry <= 0.2f) {
                if (r > 0.2f) {
                    f32 input = -r;
                    if (!(pad->ry >= 0.0f))
                        input = r;
                    V p = apply(b->world.x, b->world.y, b->world.z, b->world.pos, scale(add(b->probes[1], b->probes[3]), 0.5f), unit);
                    if (ground)
                        RigidBody_addTorqueAt(b->rigid, scale(scale(b->world.z, 2000.0f), input), p);
                    b->left = 0;
                    b->right = 1;
                    b->phaseR -= input * 0.02f;
                }
                if (l > 0.2f) {
                    f32 input = -l;
                    if (!(pad->ly >= 0.0f))
                        input = l;
                    V p = apply(b->world.x, b->world.y, b->world.z, b->world.pos, scale(add(b->probes[0], b->probes[2]), 0.5f), unit);
                    if (ground)
                        RigidBody_addTorqueAt(b->rigid, scale(scale(b->world.z, 2000.0f), input), p);
                    b->right = 0;
                    b->left = 1;
                    b->phaseL -= input * 0.02f;
                }
            } else {
                f32 input = l + r;
                if (pad->ly > 0.0f)
                    input = -input;
                if (ground)
                    RigidBody_addForceAt(b->rigid, scale(scale(b->world.z, 200.0f), input), b->pos);
                b->left = 1;
                b->right = 1;
                b->phaseL -= input * 0.015f;
                b->phaseR -= input * 0.015f;
            }
            level = volume((s32)((l + r) * 256.0f));
        }
        if (!ground) {
            b->left = 0;
            b->right = 0;
        }
        if (level)
            sound_setVolume(b->channel, 127);
        else
            sound_setVolume(b->channel, 0);
    } else {
        b->left = 0;
        b->right = 0;
    }
}
