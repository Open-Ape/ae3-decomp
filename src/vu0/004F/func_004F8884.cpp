#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

static inline Vec dot3(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

/* matching device: extract the low word of a vector as a scalar. */
static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: keep the packed result in t6 for X extraction. */
    register s128 lanes asm("t6") = (s128)v;
    asm("sll %0,%1,0" : "=r"(x) : "r"(lanes));
    return x;
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

/* Layout inferred from the event, motion and collision updates. */
struct Matrix { union { s128 row[4]; Vec v[4]; }; };
struct Params {
    u8 pad[0x1C0];
    f32 radius;
};
struct Object {
    u8 pad[0x60];
    s128 position, previous, direction;
    Vec acceleration;
    s128 velocity;
    Matrix basis, rotation;
    f32 remaining;
    u8 alignToVelocity;
    u8 pad135[7];
    Params *params;
    u8 pad140[4];
    u8 event[8];
    s32 state;
    u8 pad150[0x18];
    u8 stopped;
    u8 pad169[7];
    Vec normal;
    u8 pad180[4];
    u16 transform[2];
};
struct Event {
    Object *owner;
    s128 position, velocity, direction;
};
struct Hit {
    s128 point;
    Vec normal;
    u8 pad20[12];
    u8 hit;
};

extern "C" {
extern f32 D_00635488;
void func_00239494(void *, u32, Event);
void func_0020AF68(Object *);
void func_004526F8(Matrix *, s128, s128, s128, s128);
void func_0028FFB0(Hit *, s128, s128, s32, f32, s32, s32);
void func_004F8C60(Object *, Vec);
s32 func_001651E4(u16 *);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0015E104(Matrix *, s128, s128);
void *func_001652A8(u16 *);
void func_0015DF6C(void *, const Matrix *);
}

extern "C" void func_004F8884(Object *self)
{
    Event event;
    Matrix pose;
    Hit hit;
    f32 delta = D_00635488;
    self->remaining -= delta;
    if (self->remaining <= 0.0f) {
        event.owner = self;
        event.position = (s128)self->position;
        event.velocity = (s128)self->velocity;
        event.direction = (s128)self->direction;
        func_00239494(self->event, 1, event);
        func_0020AF68(self);
        return;
    }

    Vec p = (Vec)self->position;
    self->previous = (s128)p;
    Vec v = (Vec)self->velocity;
    Vec step = __builtin_mips5900_vmulf(15, v, delta, v);
    Vec accel = self->acceleration;
    Vec dv = __builtin_mips5900_vmulf(15, accel, delta, accel);
    /* matching device: retain the updated velocity in vf1. */
    register Vec next asm("vf1") = __builtin_mips5900_vadd(15, v, dv, v);
    self->velocity = (s128)next;
    /* matching device: keep position in vf2 while normalizing velocity. */
    register Vec pos asm("vf2") = __builtin_mips5900_vadd(15, p, step, p);
    self->position = (s128)pos;
    Vec sum = dot3(next, next);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sum, 1));
    Vec dir = __builtin_mips5900_vmulf(15, next, inv, next);
    /* matching device: separate the three live vectors before building the pose. */
    asm("" : "+j"(next), "+j"(pos), "+j"(dir));
    s128 forward = (s128)dir;
    self->direction = forward;
    if (self->alignToVelocity) {
        s128 up = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
        Vec side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)up, dir), dir, (Vec)up);
        func_004526F8(&pose, setW((s128)side, 0.0f), up, setW(forward, 0.0f), (s128)unit);
    } else {
        Matrix *basis = &self->basis;
        Matrix *rotation = &self->rotation;
        func_00441F40(&pose);
        func_00441F70(&pose, basis, rotation);
    }
    s128 r0 = pose.row[0];
    s128 r1 = pose.row[1];
    /* matching device: load row two in t5 before the first matrix store. */
    register s128 r2 asm("t5") = pose.row[2];
    s128 r3 = pose.row[3];
    /* matching device: bind the radius directly to the floating argument register. */
    register f32 radius asm("$f12");
    self->basis.row[0] = r0;
    self->basis.row[1] = r1;
    self->basis.row[2] = r2;
    /* matching device: load the radius between the last two row stores. */
    asm("lwc1 %0,%1" : "=f"(radius) : "m"(self->params->radius));
    self->basis.row[3] = r3;
    /* matching device: put the endpoint load in the collision call delay slot. */
    register s128 dest asm("a2") = self->position;
    func_0028FFB0(&hit, (s128)self->previous, dest, 0, radius, 3, 0);
    if (hit.hit) {
        Vec n = hit.normal;
        Vec prev = (Vec)self->previous;
        Vec cur = (Vec)self->position;
        /* matching device: keep displacement in vf1 through the reciprocal square root. */
        register Vec move asm("vf1") = __builtin_mips5900_vsub(15, cur, prev, cur);

        Vec mag = dot3(move, move);
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, mag, 1));
        /* matching device: use vf2 for the unit displacement. */
        register Vec proj asm("vf2") = __builtin_mips5900_vmulf(15, move, inv, move);

        /* matching device: keep the displacement live through normalization. */
        asm("" : "+j"(proj) : "j"(move));
        /* matching device: reuse vf1 for the contact dot product. */
        register Vec result asm("vf1") = dot3(n, proj);
        /* matching device: finish the dot product before extracting its low word. */
        asm("" : "+j"(result));
        if (getX(result) < 0.0f) {
            s32 stop = 1;
            /* matching device: keep the flag load in the branch delay slot. */
            while (0) {}
            self->stopped = stop;
            self->normal = n;
            s128 point = hit.point;
            self->position = point;
            func_004F8C60(self, n);
            self->state = 3;
            return;
        }
    }
    if (func_001651E4(self->transform)) {
        func_00441F40(&pose);
        Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
        Vec reverse = __builtin_mips5900_vsub(15, zero, (Vec)self->direction, zero);
        func_0015E104(&pose, (s128)reverse, (s128)self->position);
        func_0015DF6C(func_001652A8(self->transform), &pose);
    }
}
