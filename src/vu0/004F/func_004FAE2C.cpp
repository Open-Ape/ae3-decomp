#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations and vf0 supplies the constant vector. */
typedef float V __attribute__((vector_size(16)));
register V unit asm("vf0");

static inline V normalize(V v)
{
    V d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline V unitOf(V v)
{
    V d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}
static inline V scaled(V v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline V negate(V v)
{
    V zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* Layout and field names inferred from the parameter copies and calls. */
struct Obj;
struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Message {
    Obj *owner;
    s128 position, velocity, direction;
};
struct Matrix;
extern "C" void func_00441F40(Matrix *) throw();
typedef int Words __attribute__((vector_size(16)));
struct Matrix {
    s128 r[4];
    Matrix() throw() { func_00441F40(this); }
    Matrix(const Matrix &o) { v(0) = o.v(0); v(1) = o.v(1); v(2) = o.v(2); v(3) = o.v(3); }
    Matrix &operator=(const Matrix &o) { v(0) = o.v(0); v(1) = o.v(1); v(2) = o.v(2); v(3) = o.v(3); return *this; }
    V &v(int i) { return *(V *)&r[i]; }
    const V &v(int i) const { return *(const V *)&r[i]; }
};
struct Contact { s128 point, normal; u8 pad20[12]; u8 hit; };
struct Params {
    u8 pad00[0xA0];
    Pair impact;
    Pair expiry;
    u8 padE0[0xE0];
    Pair sound;
    u8 pad1E0[0x30];
    f32 radius;
    u8 pad214[0x4];
    f32 lifetime;
    f32 scale;
    u8 pad220[0x8];
    f32 threshold;
    u8 pad22C[0x4];
    f32 turn;
};
struct Obj {
    u8 pad00[0x70];
    V position;
    V previous;
    V direction;
    f32 speed;
    f32 acceleration;
    f32 time;
    bool tracking;
    u8 padAD[0x3];
    Obj *source;
    u8 padB4[0x4];
    void *target;
    u8 padBC[0x294];
    Params *params;
    u8 pad354[0x4];
    u8 queue[12];
    u8 pad364[0x18];
    Handle first;
    Handle second;
};

extern "C" {
Handle *func_00238C80(Handle *, V, Pair *, V, f32);
s32 func_00238D48(V, Pair *);
void func_00239494(void *, u32, Message);
void func_0020AF68(Obj *);
extern f32 D_00635488;
V func_00238DDC(void *, V);
V func_0044BD80(V, s32, f32);
void func_0028FFB0(Contact *, V, V, Obj *, s32, s32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
/* matching device: extract a vector lane through its low word. */
static inline f32 getX(V v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 dot(V a, V b)
{
    V v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    return getX(v);
}

static inline V cross(V a, V b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}
static inline V transform(const Matrix &m, V v)
{
    V t = __builtin_mips5900_vmulbc(15, m.v(0), v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, m.v(1), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.v(2), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.v(3), v, 8, t);
}
V func_0044C3C8(V, f32);
Matrix *func_00359E74(Matrix *, V);

static inline Matrix fromQuaternion(V q)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, q));
}
static inline Matrix rotation(V axis, f32 turn)
{
    Matrix m;
    f32 angle = turn * 0.5f;
    f32 sine = func_0036DA14(angle);
    V scaled = __builtin_mips5900_vmulf(15, axis, sine, axis);
    m = fromQuaternion(func_0044C3C8(scaled, func_0036DBF4(angle)));
    return Matrix(m);
}
/* Reference to one lane of a vector. matching device: const members let the calls' arguments move past their stores. */
struct Lane {
    V *const vector;
    const s32 index;
    Lane(V *v, s32 i) : vector(v), index(i) {}
};
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, Matrix *);
void func_0015E104(Matrix *, V, V);

static inline void attach(Handle *handle, const V &direction, const V &position)
{
    Matrix matrix;
    func_0015E104(&matrix, negate(direction), position);
    func_0015DF6C(func_001652A8(handle), &matrix);
}

static inline V advance(Obj *self, f32 dt)
{
    V v = __builtin_mips5900_vmulf(15, self->direction, self->speed, self->direction);
    V step = __builtin_mips5900_vmulf(15, v, dt, v);
    return __builtin_mips5900_vadd(15, self->position, step, self->position);
}

/* matching device: pack the vector equality flags and reduce them to one bit. */
static inline s32 different(Words a, Words b)
{
    s128 halves = m2c_ee_ppach(0, (s128)__builtin_mips5900_pceqw(a, b));
    s32 result;
    asm("sltu %0,$0,%1" : "=r"(result) : "r"(~(u64)halves));
    return result;
}

void func_004FAE2C(Obj *self)
{
    f32 dt = D_00635488;
    self->time += dt;
    if (self->params->lifetime <= self->time) {
        Handle out;
        Pair pair = self->params->expiry;
        /* matching device: read both vectors as 128-bit integers, which keeps the scale load after them. */
        func_00238C80(&out, (V)*(s128 *)&self->position, &pair, (V)*(s128 *)&self->direction, self->params->scale);
        V heading = self->direction;
        V velocity = scaled(heading, self->speed);
        Message message;
        message.owner = self;
        message.position = *(s128 *)&self->position;
        message.velocity = (s128)velocity;
        message.direction = (s128)heading;
        func_00239494(self->queue, 1, message);
        func_0020AF68(self);
        return;
    }

    self->position = advance(self, dt);
    self->speed += self->acceleration * dt;
    if (self->tracking) {
        V target = func_00238DDC(self->target, self->position);
        V aim = unitOf(__builtin_mips5900_vsub(15, target, self->position, target));
        Words dirBits = (Words)self->direction;
        V dir = (V)dirBits;
        /* matching device: hold this copy as a 128-bit integer; as a word vector it is loaded into another register. */
        s128 aimBits = (s128)aim;
        f32 cosine = dot(aim, dir) / (__builtin_sqrtf(dot(aim, aim)) * __builtin_sqrtf(dot(dir, dir)));
        if (cosine < self->params->threshold) {
            self->tracking = false;
        } else if (different((Words)aimBits, dirBits)) {
            Matrix applied = rotation(cross(dir, aim), self->params->turn);
            self->direction = normalize(transform(applied, self->direction));
        }
    }

    V *position = &self->position;
    Contact contact;
    Obj *source = self->source;
    func_0028FFB0(&contact, self->previous, self->position, source, 3, 0, self->params->radius);
    if (contact.hit) {
        s128 point = contact.point;
        *(s128 *)&self->position = point;
        Handle out;
        Pair pair = self->params->impact;
        func_00238C80(&out, (V)point, &pair, (V)contact.normal, self->params->scale);
        pair = self->params->sound;
        func_00238D48(self->position, &pair);
        func_0020AF68(self);
        return;
    }
    {
        /* matching device: keep the previous position in vf2. */
        register V old asm("vf2") = self->position;
        self->previous = old;
        V step = scaled(scaled(self->direction, self->speed), dt);
        self->position = __builtin_mips5900_vadd(15, old, step, old);
    }
    if (func_001651E4(&self->first)) {
        Lane first(position, 3);
        self->position = func_0044BD80(self->position, 3, 1.0f);
        attach(&self->first, self->direction, self->position);
    }
    if (func_001651E4(&self->second)) {
        Lane second(position, 3);
        self->position = func_0044BD80(self->position, 3, 1.0f);
        attach(&self->second, self->direction, self->position);
    }
}
}
