/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic. */
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

struct Name {
    u128 lo, hi;
    bool operator==(const Name &n) const
    {
        /* matching device: compare both packed halves with the EE helper. */
        return sameName(lo, n.lo) && sameName(hi, n.hi);
    }
};

struct Matrix { s128 rows[4]; };
struct Sample { s128 value[7]; };

/* Layout inferred from the interpolation, matrix and sound calls. */
struct Owner {
    u8 pad[0x30];
    s128 position;
    u8 pad40[0x2F4];
    f32 rate, scale;
    u8 pad33C[0x394];
    Matrix rotation;
    u8 pad710[0x110];
    Matrix world;
};
struct Seesaw {
    u8 pad[0x14];
    Owner *owner;
    u8 pad18[0x48];
    Vec target, current;
    f32 timer;
    u8 pad84[0x1C];
    Sample sample;
    u8 pad110[0x70];
    void *handle;
    f32 time, angle, previous;
    s32 count;
};

extern "C" {
extern char D_0071B360[], D_0071BC30[], D_0071BC48[], D_0071BC60[], D_0071BC78[], D_0071B4C0[];
void Timer_advance(f32 *, f32);
void EntityStateMachine_update(void *);
Name EntityStateMachine_getStateName(void *);
Name Octaword_fromText(const char *);
void Matrix_construct(Matrix *);
Matrix *Matrix_invert(Matrix *, const Matrix *);
s128 simd_withW(s128, f32);
s128 multiplyMatrixVector(const Matrix *, s128);
f32 Vector_dot(s128, s128);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void luaParam_setNamespace(s32);
f32 luaParam_getNumber(const char *, f32);
Name luaParam_getName(const char *, const char *);
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
}

static inline Vec normalize(Vec d)
{
    /* matching device: keep the length in vf2 while scaling the input in vf1. */
    register Vec sum asm("vf2") = __builtin_mips5900_vmul(15, d, d, d);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    return __builtin_mips5900_vmulf(15, d,
        __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sum, 1)), d);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word for transfer to the FPU. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Matrix inverse(Matrix m)
{
    Matrix tmp;
    Matrix_construct(&tmp);
    return *Matrix_invert(&tmp, &m);
}

static inline Matrix rotation(s128 q)
{
    Matrix tmp;
    Matrix_construct(&tmp);
    return *Matrix_fromQuaternion(&tmp, q);
}

extern "C" void Seesaw_onUpdate(Seesaw *self)
{
    ++self->count;
    Timer_advance(&self->time, 1.0f);
    Timer_advance(&self->timer, 1.0f);
    EntityStateMachine_update(self->handle);
    Name name = EntityStateMachine_getStateName(self->handle);
    Name key = Octaword_fromText(D_0071B360);
    if (name == key) {
        /* matching device: stage the seven vectors in the original copy order. */
        Sample sample;
        s128 v1 = self->sample.value[1];
        s128 v2 = self->sample.value[2];
        s128 v3 = self->sample.value[3];
        sample.value[0] = self->sample.value[0];
        sample.value[1] = v1;
        sample.value[3] = v3;
        sample.value[2] = v2;
        sample.value[4] = self->sample.value[4];
        sample.value[5] = self->sample.value[5];
        sample.value[6] = self->sample.value[6];
        s128 position = sample.value[0];
        Matrix m = inverse(self->owner->world);
        self->target = (Vec)multiplyMatrixVector(&m, simd_withW(position, 1.0f));
    } else {
        self->target = unit;
    }

    Vec v = self->current;
    Vec delta = __builtin_mips5900_vsub(15, self->target, v, v);
    delta = __builtin_mips5900_vmulf(15, delta, self->owner->rate, delta);
    f32 scale = self->owner->scale;
    self->current = __builtin_mips5900_vadd(15, v, delta, v);
    self->previous = self->angle;
    self->angle = getX(self->current) * scale * 0.0249999985f;

    /* matching device: construct the two packed directions from scalar pairs. */
    s128 up = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 1.0f);
    Vec dir = normalize((Vec)m2c_ee_vec4_bits(self->angle, 1.0f, 0.0f, 1.0f));
    f32 dot = Vector_dot(up, (s128)dir) + 1.0f;
    /* matching device: reload the saved direction before moving the up vector. */
    __asm__("" : "+j"(dir));
    /* matching device: assign the cross product inputs to vf1 and vf2. */
    register Vec left asm("vf1") = (Vec)up;
    register Vec right asm("vf2") = dir;
    Vec acc = __builtin_mips5900_vopmula(left, right);
    Vec cross = __builtin_mips5900_vopmsub(acc, right, left);
    f32 len = __builtin_sqrtf(dot + dot);
    Vec axis = __builtin_mips5900_vmulf(15, cross, 1.0f / len, cross);
    s128 q = simd_withW((s128)axis, len * 0.5f);
    self->owner->rotation = rotation(q);

    luaParam_setNamespace(0);
    f32 old = self->previous;
    f32 now = self->angle;
    /* matching device: take the magnitude in the original scalar register. */
    __asm__("abs.s %0,%1" : "=f"(now) : "f"(now));
    /* matching device: take the magnitude in the original scalar register. */
    __asm__("abs.s %0,%1" : "=f"(old) : "f"(old));
    f32 a = luaParam_getNumber(D_0071BC30, 0.0f);
    f32 b = luaParam_getNumber(D_0071BC48, 0.0f);
    Name first = luaParam_getName(D_0071BC60, D_0071B4C0);
    Name second = luaParam_getName(D_0071BC78, D_0071B4C0);
    if ((a - old) * (a - now) < 0.0f)
        sound_playAt(first, self->owner->position, 64, 64, 0, 0, 0, 1.0f);
    if ((b - old) * (b - now) < 0.0f)
        sound_playAt(second, self->owner->position, 64, 64, 0, 0, 0, 1.0f);
}
