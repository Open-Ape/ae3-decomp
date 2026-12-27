#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the reciprocal square roots and the translation matrix. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* matching device: values kept over a call go through the word vector type into a general register. */
typedef int Words __attribute__((vector_size(16)));

struct Matrix { s128 x, y, z, w; };
struct Name { s128 lo, hi; };
struct Hit { Vec point, normal; u8 pad20[0xC]; bool found; };
struct Pad {
    u32 held, pressed;
    f32 lx, ly, rx, ry;
    bool isHeld(u32 mask) const { return (held & mask) != 0; }
};

/* Layout inferred from the two control sticks, the state switch and the seven effect parts. */
struct Part {
    s32 state;
    u8 pad4[0x6C];
    void set(s32 next) { if (state != 1) state = next; }
};
struct Spark { u8 pad0[4]; bool active; };
struct Motion {
    s128 direction;
    Vec position;
    u8 pad20[0x80];
    Vec velocity;
    u8 padB0[0x10];
    Vec spin;
    u8 padD0[0x30];
    f32 mass;
    u8 pad104[0xC];
};
struct Owner {
    u8 pad0[0x7C0];
    Motion motion;
    void *model;
    bool active;
    u8 pad8D5[0xB];
    Matrix world;
    u8 pad920[0x44];
    f32 turn;
    s32 state;
    u32 frames;
    f32 elapsed, lift, left, right;
    u8 pad980[8];
    f32 charge, cooldown;
    bool locked, grounded, turning;
    u8 pad993[5];
    Spark *spark;
    u8 pad99C[0x12C];
    Part parts[7];
};

extern "C" {
extern const Pad pads_states;
extern const f32 game_pictureTime;
extern const Name D_0071F310, D_0071F330;
void LineHit_construct(Hit *, Vec, Vec, Owner *, s32, s32);
s128 simd_Vector_with(s128, s32, f32);
void VehicleEntity_robot_setState(Owner *, s32);
/* matching device: this call passes more arguments than the matched definition takes. */
void VehicleEntity_robot_playLanding01Sound(Owner *);
/* matching device: this call passes more arguments than the matched definition takes. */
void VehicleEntity_robot_playLanding02Sound(Owner *);
void VehicleEntity_robot_playWalkSound(Owner *);
void VehicleEntity_robot_playSidestepSound(Owner *);
void VehicleEntity_robot_playTurnSound(Owner *);
/* matching device: this call passes more arguments than the matched definition takes. */
void VehicleEntity_robot_playBoostNormalSound(Owner *);
void VehicleEntity_robot_playMotion(Owner *, s32);
void VehicleEntity_robot_turnToTarget(Owner *);
void VehicleEntity_robot_hitInSphere(Owner *, const Matrix *, f32, f32);
void RigidBody_getMatrix(Motion *, Matrix *);
void RigidBody_addForceAt(Motion *, Vec, Vec);
void RigidBody_addTorqueAt(Motion *, Vec, Vec);
s32 Puppet_getMarkMatrixByName(void *, const Name *, Matrix *);
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
}

/* matching device: always_inline and const parameters load each constant where it is packed. */
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w) __attribute__((always_inline));
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec point4(const f32 x, const f32 y, const f32 z, const f32 w) { return (Vec)vec4(x, y, z, w); }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec mul(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline Vec scale(f32 f, Vec v) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

static inline Vec rotate(const Vec &x, const Vec &y, const Vec &z, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, x, v, 1, x);
    a = __builtin_mips5900_vmaddbc(15, a, y, v, 2, y);
    return __builtin_mips5900_vmaddbc(15, a, z, v, 4, z);
}

static inline Vec transform(const Vec &x, const Vec &y, const Vec &z, const Vec &w, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, x, v, 1, x);
    a = __builtin_mips5900_vmaddbc(15, a, y, v, 2, y);
    a = __builtin_mips5900_vmaddbc(15, a, z, v, 4, z);
    return __builtin_mips5900_vmaddbc(15, a, w, v, 8, v);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_construct(&m);
    Matrix_multiply(&m, &a, &b);
    return m;
}

static inline Matrix Translate(s128 offset)
{
    Matrix m;
    Matrix_construct(&m);
    Vec w;
    /* matching device: the two masked moves define all four lanes. */
    w = __builtin_mips5900_vmove(7, (Vec)offset, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

/* A reference to one lane of a vector. */
struct Lane {
    s128 *vector;
    s32 index;
    Lane(s128 *v, s32 i) : vector(v), index(i) {}
    void operator=(f32 value) { s128 &v = *vector; v = simd_Vector_with(v, index, value); }
};

/* One stick drives the paddle on its side: a push along the stick and a turn about the paddle point. */
static inline void paddle(Owner *b, const f32 amount, const f32 x, const f32 y, const f32 side)
{
    s128 direction = (s128)(Words)normalized(point4(-x, 0.0f, -y, 0.0f));
    Vec point = transform((Vec &)b->world.x, (Vec &)b->world.y, (Vec &)b->world.z, (Vec &)b->world.w,
                          point4(side, 0.0f, 0.0f, 1.0f));
    f32 force = y > 0.0f ? 400.0f : 600.0f;
    if (b->state == 3)
        RigidBody_addForceAt(&b->motion, scale(rotate((Vec &)b->world.x, (Vec &)b->world.y, (Vec &)b->world.z, (Vec)(Words)direction), amount * force), b->motion.position);
    else
        RigidBody_addForceAt(&b->motion, scale(rotate((Vec &)b->world.x, (Vec &)b->world.y, (Vec &)b->world.z, (Vec)(Words)direction), amount * 50.0f), b->motion.position);
    RigidBody_addTorqueAt(&b->motion, scale(scale(rotate((Vec &)b->world.x, (Vec &)b->world.y, (Vec &)b->world.z, (Vec)(Words)direction), 4000.0f), amount),
                  point);
}

static inline void setEnds(Owner *b, s32 state)
{
    b->parts[0].set(state);
    b->parts[5].set(state);
    b->parts[6].set(state);
}

static inline void setSide(Owner *b, s32 side, s32 state)
{
    b->parts[1 + side].set(state);
    b->parts[3 + side].set(state);
    b->parts[5 + side].set(state);
}

/* Lets the robot stand on the ground and drives it: sticks for the legs and jumps, two buttons for punches, both
 * together for the boosted attack. */
extern "C" void VehicleEntity_robot_drive(Owner *b, f32 dt)
{
    Hit hit;
    LineHit_construct(&hit, b->motion.position, add(b->motion.position, point4(0.0f, -20.0f, 0.0f, 0.0f)), b, 6, 0);
    if (hit.found) {
        b->motion.position = add(hit.point, point4(0.0f, 20.0f, 0.0f, 0.0f));
        Lane((s128 *)&b->motion.velocity, 1) = 0.0f;
        if (b->state == 4) {
            VehicleEntity_robot_setState(b, 3);
            VehicleEntity_robot_playLanding01Sound(b);
        } else if (b->state == 0) {
            VehicleEntity_robot_setState(b, 1);
            VehicleEntity_robot_playLanding01Sound(b);
        }
        if (!b->grounded) {
            if (b->state != 1)
                VehicleEntity_robot_playLanding02Sound(b);
            b->grounded = 1;
        }
    } else {
        b->grounded = 0;
    }
    b->motion.spin = scale(b->motion.spin, 0.9f);
    if (b->state < 4 || b->state == 11 || b->state == 12)
        b->motion.velocity = mul(b->motion.velocity, point4(0.9f, 0.99f, 0.9f, 0.0f));
    else
        b->motion.velocity = scale(b->motion.velocity, 0.99f);
    if (b->state)
        RigidBody_addForceAt(&b->motion, scale(b->motion.mass, point4(0.0f, -294.0f, 0.0f, 0.0f)), b->motion.position);

    /* matching device: the named zero stays in a register for the paddle vectors. */
    f32 zero = 0.0f;
    b->turn = zero;
    if (b->active) {
        const Pad *pad = &pads_states;
        f32 l = __builtin_sqrtf(pad->ly * pad->ly + pad->lx * pad->lx);
        f32 r = __builtin_sqrtf(pad->ry * pad->ry + pad->rx * pad->rx);
        if (!b->locked) {
            if (l > 0.2f)
                paddle(b, l, pad->lx, pad->ly, 10.0f);
            if (r > 0.2f)
                paddle(b, r, pad->rx, pad->ry, -10.0f);
            if (b->state == 3) {
                f32 x = pad->lx + pad->rx;
                f32 y = pad->ly + pad->ry;
                if (x > 1.0f) {
                    VehicleEntity_robot_playMotion(b, 9);
                    b->turn = x * -0.05f;
                    setSide(b, 0, 3);
                    setSide(b, 1, 0);
                    if (!b->turning)
                        VehicleEntity_robot_playSidestepSound(b);
                } else if (x < -1.0f) {
                    VehicleEntity_robot_playMotion(b, 8);
                    b->turn = x * -0.05f;
                    setSide(b, 1, 3);
                    setSide(b, 0, 0);
                    if (!b->turning)
                        VehicleEntity_robot_playSidestepSound(b);
                } else {
                    setEnds(b, 2);
                    b->parts[1].set(0);
                    b->parts[2].set(0);
                    b->parts[3].set(0);
                    b->parts[4].set(0);
                    if (y < -1.0f) {
                        VehicleEntity_robot_playMotion(b, 4);
                        if (!b->turning)
                            VehicleEntity_robot_playWalkSound(b);
                    } else if (y > 1.0f) {
                        VehicleEntity_robot_playMotion(b, 5);
                        if (!b->turning)
                            VehicleEntity_robot_playWalkSound(b);
                    } else if (pad->ly > 0.2f && pad->ry < -0.2f) {
                        VehicleEntity_robot_playMotion(b, 6);
                        if (!b->turning)
                            VehicleEntity_robot_playTurnSound(b);
                    } else if (pad->ly < -0.2f && pad->ry > 0.2f) {
                        VehicleEntity_robot_playMotion(b, 7);
                        if (!b->turning)
                            VehicleEntity_robot_playTurnSound(b);
                    } else {
                        b->turning = 0;
                        VehicleEntity_robot_playMotion(b, 3);
                    }
                }
            }
            if (pad->lx < -0.9f)
                b->left += dt;
            else
                b->left = 0.0f;
            if (pad->rx > 0.9f)
                b->right += dt;
            else
                b->right = 0.0f;
            Name name, other;
            Matrix m;
            switch (b->state) {
            case 3:
                if (b->grounded && b->left > 0.0f && b->right > 0.0f &&
                    (b->left < 0.3f || b->right < 0.3f)) {
                    VehicleEntity_robot_setState(b, 4);
                } else if (b->cooldown <= 0.0f) {
                    if (pad->pressed & 0x1000)
                        VehicleEntity_robot_setState(b, 6);
                    else if (pad->pressed & 0x8000)
                        VehicleEntity_robot_setState(b, 5);
                }
                break;
            case 4:
                b->lift += dt;
                if (b->lift < 0.1f)
                    RigidBody_addForceAt(&b->motion, point4(0.0f, 2000.0f, 0.0f, 0.0f), b->motion.position);
                if (b->lift > 0.5f)
                    setEnds(b, 2);
                if (b->cooldown <= 0.0f) {
                    if (pad->pressed & 0x1000)
                        VehicleEntity_robot_setState(b, 9);
                    else if (pad->pressed & 0x8000)
                        VehicleEntity_robot_setState(b, 8);
                }
                break;
            case 5:
            case 6:
            case 8:
            case 9:
                if (b->elapsed > 0.8f) {
                    VehicleEntity_robot_setState(b, 3);
                    break;
                }
                if (b->elapsed > 0.4f && b->elapsed < 1.0f) {
                    RigidBody_addForceAt(&b->motion, scale((Vec &)b->world.z, 3000.0f), b->motion.position);
                    setEnds(b, 3);
                }
                if (b->elapsed < 0.5f && pad->isHeld(0x1000) && pad->isHeld(0x8000) &&
                    !b->locked && b->cooldown <= 0.0f) {
                    VehicleEntity_robot_setState(b, 7);
                    break;
                }
                if (b->elapsed > 0.5f) {
                    name = D_0071F310;
                    if (b->state == 5 || b->state == 8)
                        name = other = D_0071F330;
                    Matrix_construct(&m);
                    Puppet_getMarkMatrixByName(b->model, &name, &m);
                    VehicleEntity_robot_hitInSphere(b, &m, 30.0f, 30.0f);
                }
                if (b->spark->active)
                    VehicleEntity_robot_turnToTarget(b);
                break;
            case 7:
                b->cooldown = 0.2f;
                if (pad->isHeld(0x1000) && pad->isHeld(0x8000) && b->charge * 0.5f < 1.0f) {
                    b->charge += dt + 0.01f;
                    RigidBody_addForceAt(&b->motion, scale((Vec &)b->world.z, 2000.0f), b->motion.position);
                    if (b->spark->active)
                        VehicleEntity_robot_turnToTarget(b);
                } else {
                    if (b->charge * 0.5f >= 1.0f)
                        VehicleEntity_robot_setState(b, 11);
                    else
                        VehicleEntity_robot_setState(b, 3);
                    break;
                }
                if (b->elapsed > 0.1f) {
                    Matrix_construct(&m);
                    RigidBody_getMatrix(&b->motion, &m);
                    m = m * Translate(vec4(0.0f, 0.0f, 30.0f, 0.0f));
                    VehicleEntity_robot_hitInSphere(b, &m, 40.0f, 40.0f);
                }
                break;
            case 12:
                if (b->elapsed < 0.1f)
                    RigidBody_addForceAt(&b->motion, point4(0.0f, 500.0f, 0.0f, 0.0f), b->motion.position);
                if (b->elapsed > 0.5f)
                    VehicleEntity_robot_setState(b, 3);
                break;
            }
        }
    }
    b->charge -= 0.01f;
    if (b->charge < 0.0f) {
        b->charge = 0.0f;
        if (b->state == 11) {
            VehicleEntity_robot_playBoostNormalSound(b);
            VehicleEntity_robot_setState(b, 3);
        }
    }
    b->elapsed += dt;
    if (b->cooldown > 0.0f)
        b->cooldown -= game_pictureTime;
}
