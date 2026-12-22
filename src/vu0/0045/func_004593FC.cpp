#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector calculations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant basis vector. */
register Vec unit asm("vf0");

struct Matrix {
    s128 row[4];
};

/* Compare four packed words and reduce the mask to a single flag. */
static inline s32 Equal(s128 a, s128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s128 packed = (s128)__builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)mask);
    s64 differs;
    /* matching device: invert the packed mask with the 64-bit NOR. */
    asm("nor %0,$0,%1" : "=r"(differs) : "r"(packed));
    /* matching device: read the 64-bit flag through its low word in t7, so the zero test stays a value. */
    register s64 wide asm("t7") = differs == 0;
    register s32 flag asm("t7");
    return flag;
}

struct Name {
    s128 lo, hi;
    Name() : lo(0), hi(0) {}
    bool operator==(const Name &n) const { return Equal(lo, n.lo) && Equal(hi, n.hi); }
};

struct Object;
struct Target;
struct Message {
    s128 direction, position;
    f32 strength;
    s128 key;
    s64 serial;
};
struct VTable {
    u8 pad[0x18];
    s32 (*notify)(Target *, Object *, s32, Message *);
};
struct Target { VTable *vt; };
struct Entry { Target *target; s32 part; };
struct List { Entry *items; s32 count; u8 active; };
struct Handle {
    s16 id, generation;
    Handle() {}
    Handle(s32 i) : id(i), generation(i) {}
};

/* Layout inferred from the matrix, message, effect and sound calls. */
struct Params {
    u8 pad[0x40];
    s128 key;
    u8 pad50[0x10];
    Name hitEffect;
    u8 pad80[0x20];
    Name endEffect;
    u8 padC0[0x60];
    Name hitSound;
    u8 pad140[0x20];
    Name endSound;
    u8 pad180[0x24];
    f32 strength;
    u8 pad1A8[4];
    f32 scale, radius;
    u8 pad1B4[12];
    s32 persistent;
};
struct Object {
    u8 pad[0x60];
    s128 position;
    u8 pad70[0x10];
    s128 rotation, velocity;
    u8 padA0[0x10];
    f32 delay, angle;
    Params *params;
    u8 padBC[12];
    s32 state;
    Target *target;
    u8 padD0[4];
    u8 expired;
    u8 padD5[11];
    s128 normal;
    u8 padF0[4];
    void *owner;
    s64 serial;
    u8 active;
};

extern "C" {
extern Matrix D_0072DD10;
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_00441F40(Matrix *);
void *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix func_0010647C(s128);
Matrix *func_004585E0(Matrix *, s128);
void func_0028552C(List *, s128, void *, s32, f32);
void func_0044BE94(List *);
void func_0020AF68(Object *);
void func_00458580(s32 *, s32);
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32);
void func_0020C0F8(f32, f32, f32, f32);
void *func_00165494(Handle *, Name *, s128, Vec, s128);
}

/* matching device: the compiler rejects a direct cast of an inlined vector result. */
static inline s128 Bits(Vec v) { return (s128)v; }

static inline f32 Low(s128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline s128 WithW(s128 v, f32 w)
{
    s128 t;
    /* matching device: set W while preserving the first three lanes. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (s128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w((v4si)t), (v2di)v);
}

static inline Vec Scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec Squares(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec Transform(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, (Vec)m.row[0]);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[1], v, 2, (Vec)m.row[1]);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[2], v, 4, (Vec)m.row[2]);
    return __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[3], v, 8, (Vec)m.row[3]);
}

static inline Vec Normalize(Vec v)
{
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, Squares(v), 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Vec Negate(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline Matrix Translate(s128 t)
{
    Matrix m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    s128 r1 = (s128)__builtin_mips5900_pcpyud(r3, z);
    s128 r0 = (s128)__builtin_mips5900_prot3w((v4si)r1);
    s128 r2 = (s128)__builtin_mips5900_prot3w((v4si)r0);
    m.row[3] = (s128)w;
    m.row[0] = r0;
    m.row[1] = r1;
    m.row[2] = r2;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    s128 r0 = func_0044BD3C(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = r0;
    m.row[1] = r1;
    m.row[2] = r2;
    m.row[3] = r3;
    return Matrix(m);
}

static inline Matrix Scaling(f32 s)
{
    Matrix m;
    func_00441F40(&m);
    return Matrix(*func_004585E0(&m, func_0044BD3C(s, s, s, 0.0f)));
}

static inline Handle Create(Name name, s128 position, s128 size, s128 direction)
{
    Handle h;
    func_00165494(&h, &name, position, (Vec)size, direction);
    return h;
}

static inline Handle Effect(Name name, s128 position, s128 direction)
{
    if (name == Name())
        return Handle(-1);
    Handle h = Create(name, position, func_0044BD3C(1.0f, 1.0f, 1.0f, 0.0f), direction);
    return Handle(h);
}

struct Voice {
    s32 id;
    Voice(s32 i) { func_00458580(&id, i); }
};

static inline void Sound(Name name, s128 position)
{
    if (name == Name()) {
        Voice silent(0);
    } else {
        func_0036252C(&name, position, 64, 64, 0, 0, 0, 1.0f);
    }
}

extern "C" void func_004593FC(Object *self)
{
    if (!self->active)
        return;
    s128 position = (D_0072DD10 * Translate(self->position) * func_0010647C(self->rotation) * RotY(self->angle)
                     * Scaling(self->params->scale)).row[3];
    bool hit = false, reflected = false;
    List list;
    func_0028552C(&list, position, self->owner, 4, self->params->radius);
    for (s32 i = 0; i < list.count; i++) {
        Vec along = Transform(D_0072DD10, (Vec)WithW(self->velocity, 0.0f));
        Target *target = list.items[i].target;
        s32 part = list.items[i].part;
        f32 strength = self->params->strength;
        s128 key = self->params->key;
        Vec direction = Normalize(along);
        Message message;
        message.direction = (s128)direction;
        message.position = position;
        message.strength = strength;
        message.key = key;
        message.serial = self->serial;
        s32 result = target->vt->notify(target, self, part, &message);
        /* matching device: use the XOR test for a hit. */
        if ((result ^ 1) == 0) {
            hit = true;
            self->target = list.items[i].target;
        }
        if (result == 3)
            reflected = true;
    }
    func_0044BE94(&list);
    if (hit && !self->params->persistent) {
        func_0020AF68(self);
        s128 direction = Bits(Negate(Transform(D_0072DD10, (Vec)WithW(self->rotation, 0.0f))));
        s128 at = Bits(Transform(D_0072DD10, (Vec)WithW(self->position, 1.0f)));
        Effect(self->params->hitEffect, at, direction);
        Sound(self->params->hitSound, self->position);
        self->state = 2;
        func_0020C0F8(1.5f, 1.5f, 1.5f, 1.2f);
    } else if (reflected) {
        Vec velocity = Scale((Vec)self->velocity, -1.0f);
        self->velocity = (s128)velocity;
        Vec rotation = Scale((Vec)self->rotation, -1.0f);
        self->rotation = (s128)rotation;
        self->active = 0;
        self->delay = 0.2f;
        self->velocity = Bits(Scale(rotation, __builtin_sqrtf(Low(Bits(Squares(velocity))))));
    } else if (self->expired) {
        s128 at = Bits(Transform(D_0072DD10, (Vec)WithW(self->position, 1.0f)));
        func_0020C0F8(0.5f, 0.5f, 0.5f, 0.2f);
        func_0020AF68(self);
        s128 normal = self->normal;
        Effect(self->params->endEffect, at, normal);
        /* matching device: keep the normal live past the effect call, so the position argument is set first. */
        asm("" : : "r"(normal));
        Sound(self->params->endSound, at);
        self->state = 3;
    }
}
