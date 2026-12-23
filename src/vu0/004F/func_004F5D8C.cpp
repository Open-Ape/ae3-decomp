/* matching device: -mvu0-use-vf1-vf31 enables vector operations and vf0 supplies the constant vector. */
#include "common.h"
typedef float V __attribute__((vector_size(16)));
register V unit asm("vf0");

static inline u128 Q(V a) { return (u128)a; }
typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack two scalar lanes. */
static inline Vec pair(f32 hi, f32 lo)
{
    u128 t;
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(hi), "r"(lo));
    return (Vec)t;
}
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy = pair(y, x);
    Vec zw = pair(w, z);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline V normalize(V v)
{
    V d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline V negate(V v)
{
    V zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* Layout and field names inferred from the parameter copies and calls. */
struct Obj;
struct Pair { s32 a[8]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Message {
    Obj *owner;
    u128 position, velocity, direction;
};
struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Row { u128 q; };
struct Matrix { Row r[4]; Matrix() { func_00441F40(this); } };
struct Hit {
    u128 direction, position;
    f32 power;
    u128 item;
    u64 id;
};
struct Methods {
    void *pad[6];
    s32 (*notify)(Obj *, Obj *, s32, Hit *);
};
struct Entry { Obj *target; s32 part; };
/* matching device: each query returns its own list type, so the stack slots are not shared. */
struct SphereList { Entry *entries; s32 count; u8 status; };
struct LineList { Entry *entries; s32 count; u8 status; };
struct CapsuleList { Entry *entries; s32 count; u8 status; };
struct Impact { u128 position; s32 priority; };
struct Params {
    u8 pad00[0x40];
    u128 item;
    u8 pad50[0x10];
    Pair first;
    u8 pad80[0x20];
    Pair wall;
    u8 padC0[0x60];
    Pair second;
    u8 pad140[0x20];
    Pair sound;
    u8 pad180[0x24];
    f32 power;
    u8 pad1A8[0x4];
    f32 scale;
    f32 radius;
    u8 pad1B4[0xC];
    s32 ignore;
};
struct Obj {
    Methods *methods;
    u8 pad04[0x5C];
    u128 position;
    u128 previous;
    u128 direction;
    u128 velocity;
    u8 padA0[0x14];
    f32 duration;
    u8 padB8[0x4];
    Params *params;
    u8 padC0[0x4];
    u8 queue[12];
    Obj *target;
    u8 padD4[0x4];
    bool blocked;
    u8 padD9[0x7];
    u128 normal;
    s32 mode;
    Obj *source;
    u64 id;
    bool active;
};

/* matching device: compare through xor so that the result stays a flag. */
static inline bool is(s32 a, s32 b) { return (a ^ b) == 0; }
extern "C" {
/* matching device: the record is passed by value here; the definition takes its address. The returned handle is unused. */
void func_00238C80(Handle *, u128, Pair, u128, f32);
/* matching device: the record is passed by value here; the definition takes its address. */
s32 func_00238D48(u128, Pair);
void func_00239494(void *, u32, Message);
void func_0020AF68(Obj *);
void func_0028552C(SphereList *, u128, f32, Obj *, s32);
void func_002855C4(LineList *, u128, u128, Obj *, s32);
void func_0028565C(CapsuleList *, u128, u128, f32, Obj *, s32);
void func_0044BE94(void *);
s32 func_00207F84();
extern Impact D_00693E90;
extern f32 D_00635488;
/* matching device: the matrix is returned by value here; the definition takes the output address. */
Matrix func_00238DF8(u128);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
u128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
extern u8 D_00698E48[];
f32 func_0036F548(void *, f32, f32);
static inline V transform(const Matrix &m, V v)
{
    V t = __builtin_mips5900_vmulbc(15, (V)m.r[0].q, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, (V)m.r[1].q, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (V)m.r[2].q, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (V)m.r[3].q, v, 8, t);
}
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

static inline Matrix multiply(const Matrix &left, const Matrix &right)
{
    Matrix result;
    func_00441F70(&result, &left, &right);
    return result;
}

static inline Matrix roll(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = MakeVec4(c, s, 0.0f, 0.0f);
    u128 y = func_0044BD3C(-s, c, 0.0f, 0.0f);
    u128 z = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    u128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = x;
    m.r[1].q = y;
    m.r[2].q = z;
    m.r[3].q = w;
    return Matrix(m);
}

static inline Matrix pitch(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = func_0044BD3C(0.0f, c, s, 0.0f);
    u128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
    u128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = x;
    m.r[1].q = y;
    m.r[2].q = z;
    m.r[3].q = w;
    return Matrix(m);
}

static inline void raise(u128 where, s32 level)
{
    if (D_00693E90.priority < level) {
        D_00693E90.position = where;
        D_00693E90.priority = level;
    }
}
void func_004F5D8C(Obj *self)
{
    s32 bounce = 0;
    s32 impact = 0;
    if (self->active) {
        switch (self->mode) {
        case 0: {
            SphereList list;
            func_0028552C(&list, self->position, self->params->radius, self->source, 4);
            for (s32 i = 0; i < list.count; ++i) {
                Hit hit;
                Obj *target = list.entries[i].target;
                f32 power = self->params->power;
                s32 part = list.entries[i].part;
                u128 item = self->params->item;
                hit.direction = Q(normalize((V)self->velocity));
                hit.position = self->position;
                hit.power = power;
                hit.item = item;
                hit.id = self->id;
                s32 result = target->methods->notify(target, self, part, &hit);
                if (is(result, 1)) {
                    impact = 1;
                    self->target = list.entries[i].target;
                }
                if (is(result, 3))
                    bounce = 1;
            }
            func_0044BE94(&list);
            break;
        }
        case 1: {
            LineList list;
            func_002855C4(&list, self->previous, self->position, self->source, 4);
            for (s32 i = 0; i < list.count; ++i) {
                Hit hit;
                Obj *target = list.entries[i].target;
                f32 power = self->params->power;
                s32 part = list.entries[i].part;
                u128 item = self->params->item;
                hit.direction = Q(normalize((V)self->velocity));
                hit.position = self->position;
                hit.power = power;
                hit.item = item;
                hit.id = self->id;
                s32 result = target->methods->notify(target, self, part, &hit);
                if (is(result, 1)) {
                    impact = 1;
                    self->target = list.entries[i].target;
                }
                if (is(result, 3))
                    bounce = 1;
            }
            func_0044BE94(&list);
            break;
        }
        case 2: {
            CapsuleList list;
            func_0028565C(&list, self->previous, self->position, self->params->radius, self->source, 4);
            for (s32 i = 0; i < list.count; ++i) {
                Hit hit;
                Obj *target = list.entries[i].target;
                f32 power = self->params->power;
                s32 part = list.entries[i].part;
                u128 item = self->params->item;
                hit.direction = Q(normalize((V)self->velocity));
                hit.position = self->position;
                hit.power = power;
                hit.item = item;
                hit.id = self->id;
                s32 result = target->methods->notify(target, self, part, &hit);
                if (is(result, 1)) {
                    impact = 1;
                    self->target = list.entries[i].target;
                }
                if (is(result, 3))
                    bounce = 1;
            }
            func_0044BE94(&list);
            break;
        }
        }
    }
    if (impact && !self->params->ignore) {
        Handle out;
        func_00238C80(&out, self->position, self->params->first, Q(negate((V)self->direction)), self->params->scale);
        func_00238D48(self->position, self->params->second);
        Message message;
        u128 position = self->position;
        u128 velocity = self->velocity;
        message.direction = Q(normalize((V)self->direction));
        message.owner = self;
        message.position = position;
        message.velocity = velocity;
        func_00239494(self->queue, 2, message);
        func_0020AF68(self);
    } else if (bounce) {
        self->direction = Q(__builtin_mips5900_vmulf(15, (V)self->direction, -1.0f, (V)self->direction));
        self->velocity = Q(__builtin_mips5900_vmulf(15, (V)self->velocity, -1.0f, (V)self->velocity));
        self->duration = 0.2f;
        self->active = false;
        Matrix b = multiply(multiply(func_00238DF8(self->direction),
                                     roll(func_0036F548(D_00698E48, -3.1415927f, 3.1415927f))),
                            pitch(func_0036F548(D_00698E48, 0.7853982f, 1.5707964f)));
        V forward = (V)MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
        f32 speed = __builtin_sqrtf(dot((V)self->velocity, (V)self->velocity));
        V dir = transform(b, forward);
        self->direction = Q(dir);
        V v = __builtin_mips5900_vmulf(15, dir, speed, dir);
        self->velocity = Q(v);
        f32 step = __builtin_sqrtf(dot(v, v)) * D_00635488 * 3.0f;
        step = step >? 0.0f;
        f32 limited = step <? 10.0f;
        V offset = __builtin_mips5900_vmulf(15, dir, limited, dir);
        self->position = Q(__builtin_mips5900_vadd(15, (V)self->position, offset, (V)self->position));
    } else if (self->blocked) {
        Handle out;
        func_00238C80(&out, self->position, self->params->wall, self->normal, 1.0f);
        func_00238D48(self->position, self->params->sound);
        Message message;
        message.owner = self;
        message.position = self->position;
        message.velocity = self->velocity;
        message.direction = self->normal;
        func_00239494(self->queue, 3, message);
        if (func_00207F84())
            raise(self->position, 2);
        func_0020AF68(self);
    }
}
}
