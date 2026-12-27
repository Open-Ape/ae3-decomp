/* Physics step of the vehicle: ground probes, steering, drive forces, braking and the wheel contacts. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 schedules the matrix and vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous coordinate. */
register Vec vz asm("vf0");
static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec vector(s128 v) { return (Vec)v; }

struct Matrix { s128 x, y, z, w; };
struct Name { s128 lo, hi; };
struct Point {
    s128 v;
    Point() {}
};
struct Hit {
    s128 point, normal;
    s32 fields[3];
    bool hit;
};
struct Contact { s128 point, normal; };
struct Pad { u8 pad[8]; f32 x, y, rx, ry; };
struct Goal {
    bool ready;
    u8 pad1[0x2F];
    Matrix matrix;
    u8 pad70[0x10];
};

/* Field names are inferred from the vehicle update and the force calls. */
struct Vehicle {
    u8 pad[0x7C0];
    s128 rotation, position;
    u8 pad7E0[0x80];
    s128 slide, velocity, spin;
    u8 pad890[0x30];
    f32 mass;
    u8 pad8C4[0xC];
    s128 probes[5];
    s128 steer;
    Matrix transform;
    u8 pad970[0x40];
    bool brake, turning, boost, contact, skid, frozen;
    u8 pad9B6[2];
    f32 response;
    u8 pad9BC[0x68];
    bool player;
    s32 state;
    f32 wheelSpin, wheelAngle, amount, input;
    u8 padA3C[0x34];
    Goal goal;
    u8 motion[0x94];
    u8 right[4], left[4];
    u8 padB8C[0x124];
    bool arrived;
    u8 padCB1[0x4F];
    u8 sound[0x10];
};

extern "C" {
extern Pad pads_states;
extern Name D_0071E9D0;
void LineHit_construct(Hit *, Vec, s128, Vehicle *, s32, s32);
/* matching device: declared as this caller uses it; the definition is void (void *, s128, s128). */
void RigidBody_addTorqueAt(void *, Vec, s128);
/* matching device: declared as this caller uses it; the definition is void (void *self, Vec vec, Vec target). */
void RigidBody_addForceAt(void *, Vec, s128);
/* matching device: declared as this caller uses it; the definition is void (State *p, u8 active). */
void VehicleEntity_car_setJumping(Vehicle *, s32);
void VehicleEntity_car_setDrifting(Vehicle *, s32);
f32 fastAtan(f32);
f32 fastSin(f32);
f32 fastCos(f32);
/* matching device: declared as this caller uses it; the definition is s128 (s128, f32). */
s128 simd_withW(Vec, f32);
void Matrix_construct(Matrix *);
/* matching device: declared as this caller uses it; the definition is Matrix * (Matrix *out, v4sf q). */
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void VehicleSound_play(void *);
s32 sound_play(const Name &);
void SkidMark_addPoint(void *, Contact *);
void SkidMark_interrupt(void *);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the scalar lanes in pairs before combining them. */
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 low(s128 v)
{
    f32 x;
    /* matching device: extract the low word without converting it. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s128 upper(s128 v)
{
    /* matching device: the upper pair moves to the low lanes to read Z. */
    return m2c_ee_pcpyud(v, 0);
}

static inline s128 high(s128 v)
{
    s128 pair;
    /* matching device: a second, separate move of the upper pair. */
    asm("pcpyud %0,%1,$0" : "=r"(pair) : "r"(v));
    return pair;
}

static inline s128 withY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: interleave X and Y in the low pair. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline s128 withW(s128 v, f32 w)
{
    /* matching device: build the homogeneous lane with a packed rotation. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec mul(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }
static inline Vec negate(Vec a) { return sub(sub(vz, vz), a); }

static inline Vec products(Vec a, Vec b)
{
    Vec t = __builtin_mips5900_vmul(15, a, b, a);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    return __builtin_mips5900_vaddbc(15, t, t, 4, t);
}

static inline f32 dot3(Vec a, Vec b)
{
    Vec t = products(a, b);
    f32 x;
    /* matching device: extract the low word straight from the vector register. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(t));
    return x;
}

static inline f32 length(Vec v) { return __builtin_sqrtf(dot3(v, v)); }

static inline Vec normalized(Vec v)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* Rotation taking the unit vector a to the unit vector b. */
static inline s128 between(Vec a, Vec b)
{
    f32 d = dot3(a, b) + 1.0f;
    f32 len = __builtin_sqrtf(d + d);
    Vec axis = cross(a, b);
    return simd_withW(__builtin_mips5900_vmulf(15, axis, 1.0f / len, axis), len * 0.5f);
}

static inline s128 axisAngle(s128 axis, f32 half)
{
    f32 sine = fastSin(half);
    Vec v = vector(axis);
    Vec xyz = scale(v, sine);
    return simd_withW(xyz, fastCos(half));
}

/* Quaternion product. */
static inline Vec compose(s128 q, Vec b)
{
    /* matching device: hold the operand in vf1, the sum in vf4 and the products in vf3. */
    register Vec a asm("vf1") = vector(q);
    register Vec m asm("vf3");
    register Vec r asm("vf4");
    Vec t;
    r = cross(a, b);
    m = __builtin_mips5900_vmul(15, a, b, m);
    Vec s = __builtin_mips5900_vmaddbc(15,
        __builtin_mips5900_vmaddbc(15, __builtin_mips5900_vmulbc(15, b, a, 8, b), a, b, 8, a), r, vz, 8, r);
    asm("" : "=j"(r) : "0"(s));
    t = __builtin_mips5900_vsubbc(15, m, m, 1, t);
    t = __builtin_mips5900_vmsubbc(15, t, vz, m, 2, t);
    r = __builtin_mips5900_vmsubbc(8, t, vz, m, 4, r);
    return r;
}

/* A reference to one lane of a quaternion. */
struct Lane {
    s128 *const row;
    const s32 index;
    Lane(s128 *r, s32 i) : row(r), index(i) {}
    operator f32() const
    {
        u128 t;
        /* matching device: keep the shift latency before extracting a lane. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(*row));
        return low(t);
    }
};
struct Quat {
    s128 v;
    Lane operator[](s32 i) { return Lane(&v, i); }
};

static inline Vec transform(Vehicle *self, Vec p)
{
    Vec x = vector(self->transform.x), y = vector(self->transform.y);
    Vec q = __builtin_mips5900_vmulbc(15, x, p, 1, x);
    q = __builtin_mips5900_vmaddbc(15, q, y, p, 2, y);
    Vec z = vector(self->transform.z), w = vector(self->transform.w);
    q = __builtin_mips5900_vmaddbc(15, q, z, p, 4, z);
    return __builtin_mips5900_vmaddbc(15, q, w, vz, 8, w);
}

static inline Vec apply(const Matrix &m, Vec p)
{
    Vec x = vector(m.x), y = vector(m.y), z = vector(m.z), w = vector(m.w);
    Vec q = __builtin_mips5900_vmulbc(15, x, p, 1, x);
    q = __builtin_mips5900_vmaddbc(15, q, y, p, 2, y);
    q = __builtin_mips5900_vmaddbc(15, q, z, p, 4, z);
    return __builtin_mips5900_vmaddbc(15, q, w, p, 8, w);
}

static inline bool take(Vehicle *self, Matrix &out)
{
    bool had = self->goal.ready;
    self->goal.ready = false;
    if (had) {
        s128 x = bits((Vec &)self->goal.matrix.x), y = bits((Vec &)self->goal.matrix.y);
        s128 z = bits((Vec &)self->goal.matrix.z), w = bits((Vec &)self->goal.matrix.w);
        out.x = x;
        out.y = y;
        out.z = z;
        out.w = w;
    }
    return had;
}

static inline Vec rotate(Vehicle *self, Vec p)
{
    Vec x = vector(self->transform.x), y = vector(self->transform.y), z = vector(self->transform.z);
    Vec q = __builtin_mips5900_vmulbc(15, x, p, 1, x);
    q = __builtin_mips5900_vmaddbc(15, q, y, p, 2, y);
    return __builtin_mips5900_vmaddbc(15, q, z, p, 4, z);
}

/* matching device: a one-byte aggregate keeps the zero extension before each test. */
struct Flag { bool on; };

extern "C" void VehicleEntity_car_drive(Vehicle *self, f32 dt)
{
    s32 count = 0;
    bool hits[5];
    Point points[5], normals[5];
    f32 depth[5];
    Hit hit;

    for (s32 i = 0; i < 5; ++i) {
        Vec probe = vector(self->probes[i]);
        Vec top = transform(self, add(probe, vector(pack(0.f, 10.f, 0.f, 0.f))));
        s128 bottom = bits(transform(self, add(probe, vector(pack(0.f, -5.f, 0.f, 0.f)))));
        hits[i] = false;
        LineHit_construct(&hit, top, bottom, self, 0, 0);
        if (hit.hit) {
            ++count;
            hits[i] = true;
            Vec ground = vector(hit.point);
            points[i].v = bits(ground);
            normals[i].v = hit.normal;
            depth[i] = length(sub(ground, vector(bottom)));
        } else {
            hits[i] = false;
        }
    }
    if (count > 0) {
        if (self->brake)
            self->spin = bits(mul(vector(self->spin), vector(pack(0.9f, 0.9f, 0.9f, 1.f))));
        else
            self->spin = bits(mul(vector(self->spin), vector(pack(0.9f, 0.5f, 0.9f, 1.f))));
        if (self->boost)
            self->spin = bits(mul(vector(self->spin), vector(pack(0.3f, 0.3f, 0.3f, 1.f))));
        self->contact = true;
    }
    for (s32 i = 0; i < 5; ++i) {
        if (hits[i]) {
            if (i != 4)
                RigidBody_addTorqueAt(&self->rotation, scale(scale(vector(self->transform.y), depth[i]), 100000.f), points[i].v);
            RigidBody_addForceAt(&self->rotation, scale(scale(vector(normals[i].v), depth[i]), 100.f), self->position);
            /* matching device: fixed vector registers keep the bounce inside the branch. */
            register Vec normal asm("vf2") = (Vec &)normals[i].v;
            register Vec slide asm("vf5") = (Vec &)self->slide;
            register Vec dot asm("vf4") = __builtin_mips5900_vmul(15, normal, slide, normal);
            dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
            dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
            f32 along;
            /* matching device: extract the low word straight from the vector register. */
            asm("sll %0,%1,0" : "=r"(along) : "r"(dot));
            register f32 loss asm("vf3") = 0.7f;
            normal = __builtin_mips5900_vmulf(15, normal, loss, normal);
            if (along < 0.f) {
                /* matching device: the factor and its product share vf1. */
                register f32 speed asm("vf1") = along;
                asm("" : "+j"(speed));
                register Vec back asm("vf1") = __builtin_mips5900_vmulf(15, normal, speed, normal);
                asm("" : "+j"(back));
                self->slide = bits(sub(slide, back));
            }
            VehicleEntity_car_setJumping(self, 0);
        }
    }
    /* matching device: the factor is loaded through t5. */
    register f32 decay asm("t5") = 0.99f;
    self->spin = bits(scale(vector(self->spin), decay));
    if (self->state > 0) {
        if (self->boost) {
            f32 mass = self->mass;
            RigidBody_addForceAt(&self->rotation, scale(vector(pack(0.f, -196.f, 0.f, 0.f)), mass), self->position);
        } else {
            f32 mass = self->mass;
            RigidBody_addForceAt(&self->rotation, scale(vector(pack(0.f, -294.f, 0.f, 0.f)), mass), self->position);
        }
    }
    if (self->contact && !self->frozen) {
        if (self->brake) {
            Vec side = vector(self->transform.x);
            Vec lateral = scale(side, dot3(vector(self->velocity), side));
            RigidBody_addForceAt(&self->rotation, scale(scale(negate(lateral), self->response), 1.f / dt), self->position);
        } else {
            Vec side = vector(self->transform.x);
            Vec lateral = scale(side, dot3(vector(self->velocity), side));
            RigidBody_addForceAt(&self->rotation, scale(scale(negate(lateral), self->response), 1.f / dt), self->position);
        }
    }

    if (self->player) {
        Pad &pad = pads_states;
        f32 amount = (pad.x * pad.x + pad.y * pad.y) <? 1.f;
        if (amount > 0.09f) {
            f32 none = 0.f;
            s128 stick = bits(normalized(vector(pack(-pad.x, none, -pad.y, none))));
            f32 angle = none;
            /* matching device: the depth is extracted and the angle cleared before the threshold is loaded. */
            register f32 z asm("t4") = low(upper(stick));
            asm volatile("" : "+f"(angle));
            register f32 tiny asm("$f1") = 0.0001f;
            asm("" : : "r"(none), "f"(tiny), "f"(z));
            if (__builtin_fabsf(z) > tiny) {
                /* matching device: both lanes move to the divider in retail order. */
                register f32 x asm("t4") = low(stick);
                asm("" : "+r"(x));
                s128 side = high(stick);
                register f32 across asm("$f12") = x;
                asm volatile("" : : "f"(across), "r"(side));
                angle = fastAtan(across / low(side));
            } else if (low(stick) > angle)
                angle = 1.5707964f;
            else
                angle = -1.5707964f;
            if (!(pad.y > 0.1f))
                angle *= 0.6f;
            if (pad.y > 0.f)
                angle = -angle;
            Matrix facing, turn, result, work;
            Matrix_construct(&turn);
            s128 q = axisAngle(pack(0.f, 1.f, 0.f, 0.f), angle * 0.5f);
            Matrix_construct(&work);
            result = *Matrix_fromQuaternion(&work, q);
            turn = result;
            facing = turn;
            Vec forward = vector(pack(0.f, 0.f, 1.f, 0.f));
            self->steer = bits(apply(facing, forward));
            self->input = amount;
        } else {
            /* matching device: pack the upper pair of (0, 0, 1, 0) first. */
            s128 zw = m2c_ee_ppacw_bits(0.f, 1.f);
            s128 xy = m2c_ee_ppacw_bits(0.f, 0.f);
            self->steer = m2c_ee_ppacw(zw, xy);
            self->input = 0.f;
        }
        if (self->contact && pad.y < -0.8f && length(vector(self->velocity)) * 0.359999955f < 80.f)
            self->skid = true;
        else
            self->skid = false;

        s128 heading = bits(rotate(self, vector(self->steer)));
        if (hits[0] || hits[1]) {
            s128 a = bits(transform(self, vector(self->probes[0])));
            s128 b = bits(transform(self, vector(self->probes[1])));
            f32 speed = length(vector(self->velocity));
            if (dot3(vector(self->velocity), vector(self->transform.z)) < 0.f)
                speed = -speed;
            if (self->brake)
                speed *= 0.16f;
            if (pad.rx * pad.rx > 0.2f) {
                RigidBody_addTorqueAt(&self->rotation, scale(scale(vector(self->transform.x), pad.rx), -30000.f), a);
                RigidBody_addTorqueAt(&self->rotation, scale(scale(vector(self->transform.x), pad.rx), -30000.f), b);
                self->turning = true;
                VehicleEntity_car_setDrifting(self, 1);
            } else {
                self->turning = false;
            }
            f32 force = speed * 350.f;
            Vec along = vector(heading);
            RigidBody_addTorqueAt(&self->rotation, scale(along, force), a);
            RigidBody_addTorqueAt(&self->rotation, scale(along, force), b);
        }
        if (hits[2] || hits[3]) {
            if (!(pad.y > 0.2f) && !(pad.y < -0.2f))
                self->slide = bits(scale(vector(self->slide), 0.99f));
            if (!self->turning) {
                f32 drive = __builtin_sqrtf(pad.y * pad.y + pad.x * pad.x);
                if (pad.y > 0.1f)
                    drive = -drive;
                if (drive < 0.f)
                    drive *= 0.5f;
                if (self->skid)
                    drive *= 0.8f;
                s128 a = bits(transform(self, vector(self->probes[2])));
                s128 b = bits(transform(self, vector(self->probes[3])));
                Vec axis = vector(self->transform.z);
                f32 force = drive * 100.f;
                RigidBody_addForceAt(&self->rotation, scale(axis, force), a);
                RigidBody_addForceAt(&self->rotation, scale(axis, force), b);
                if (self->brake) {
                    if (length(vector(self->velocity)) < 111.11109f)
                        VehicleEntity_car_setDrifting(self, 0);
                    Flag aligned;
                    aligned.on = false;
                    if (dot3(normalized(vector(self->velocity)), normalized(vector(heading))) > 0.95f) {
                        /* matching device: the second check normalises the velocity again. */
                        register Vec ahead asm("vf5") = vector(self->velocity);
                        asm("" : "+j"(ahead));
                        if (dot3(normalized(ahead), vector(self->transform.z)) > 0.95f)
                            aligned.on = true;
                    }
                    if (aligned.on)
                        VehicleEntity_car_setDrifting(self, 0);
                } else {
                    /* matching device: the velocity stays in vf2 for both tests. */
                    register Vec speed asm("vf2") = (Vec &)self->velocity;
                    if (length(speed) > 222.22218f && dot3(normalized(speed), normalized(vector(heading))) < 0.8f)
                        VehicleEntity_car_setDrifting(self, 1);
                }
            }
        }

        Flag braking;
        braking.on = false;
        if (pad.y > 0.9f && dot3(vector(self->velocity), vector(self->transform.z)) > 0.f && self->contact)
            braking.on = true;
        if (braking.on) {
            if (self->amount < 1.f)
                VehicleSound_play(self->sound);
            self->amount = 1.f;
        } else {
            self->amount = 0.f;
        }

        Matrix goal;
        Matrix_construct(&goal);
        if (take(self, goal)) {
            Vec to = negate(normalized(vector(withY(bits(normalized(vector(goal.z))), 0.f))));
            Vec from = normalized(vector(withY(self->transform.z, 0.f)));
            Quat q;
            q.v = between(from, to);
            if (q[3] < 0.999657f)
                q.v = withW(bits(scale(normalized(vector(q.v)), 0.026176f)), 0.999657f);
            void *body = &self->rotation;
            self->rotation = bits(compose(q.v, vector(self->rotation)));
            RigidBody_addForceAt(body, scale(normalized(vector(goal.z)), -2500.f), self->position);
            VehicleEntity_car_setJumping(self, 1);
        } else if (self->arrived) {
            Name name;
            name = D_0071E9D0;
            sound_play(name);
            self->arrived = false;
        }
    } else {
        self->skid = false;
    }

    if (self->amount >= 1.f && count > 0) {
        Vec drag = vector(pack(0.96f, 1.f, 0.96f, 0.f));
        self->slide = bits(mul(vector(self->slide), drag));
    }
    if (self->contact && (self->brake || self->turning || self->skid)) {
        if (hits[2]) {
            Contact at;
            at.point = points[2].v;
            at.normal = normals[2].v;
            SkidMark_addPoint(self->left, &at);
        } else {
            SkidMark_interrupt(self->left);
        }
        if (hits[3]) {
            Contact at;
            at.point = points[3].v;
            at.normal = normals[3].v;
            SkidMark_addPoint(self->right, &at);
        } else {
            SkidMark_interrupt(self->right);
        }
    } else {
        SkidMark_interrupt(self->left);
        SkidMark_interrupt(self->right);
    }
}
