/* matching device: enable VU0 for the length and the diagonal scale matrix. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));
/* matching device: vf0 supplies the last row of the scale matrix. */
register Vec unit asm("vf0");

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    u128 r[4];
    Matrix() { func_00441F40(this); }
};
struct Model { u8 pad[0x280]; Matrix transform; };
struct Link { u8 pad0[4]; Model *model; };
struct Slot;
struct Object {
    u8 pad0[4];
    Slot *slot;
    u8 pad8[0xD8];
    u128 position;
    u8 padF0[0x2C];
    f32 height;
    u8 pad120[0xF0];
    u128 size;
    u8 pad220[0x2C];
    f32 sizeY;
    u8 pad250[0xF0];
    Link *link;
};
extern "C" {
/* matching device: the flag is passed as 32 bits here; the definition takes a u8. */
void func_0033A950(Slot *, s32);
Vec *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0033A404(Slot *, const Matrix &);
void func_0033A9D8(Slot *);
}
static inline u128 SetY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X; the clobber keeps t5 free. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v) : "$13");
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}
/* matching device: `keep` is not used by the instruction. It only gives the Z row of the scale matrix one more use. */
static inline u128 SetW(u128 v, f32 w, u128 keep)
{
    Words packed;
    /* matching device: pack Z and the new W for the upper doubleword; the clobber keeps t5 free. */
    asm("ppacw %0,%1,%2" : "=r"(packed) : "r"(w), "r"(v), "j"(keep) : "$13");
    packed = __builtin_mips5900_prot3w(packed);
    return (u128)__builtin_mips5900_pcpyld((Pair)packed, (Pair)v);
}
static inline f32 GetX(u128 v)
{
    f32 x;
    /* matching device: read the low word of the 128-bit register. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 Dot(u128 a, u128 b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, (Vec)a, (Vec)b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX((u128)d);
}
static inline f32 Length(u128 v) { return __builtin_sqrtf(Dot(v, v)); }
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}
static inline Matrix Scale(u128 size)
{
    Matrix m;
    Vec s = (Vec)size;
    Vec z = __builtin_mips5900_vsub(11, s, s, s);
    Vec x = __builtin_mips5900_vmove(15, s, s);
    x = __builtin_mips5900_vsub(14, s, s, x);
    m.r[0] = (u128)x;
    m.r[1] = (u128)__builtin_mips5900_vsub(13, s, s, s);
    m.r[2] = (u128)z;
    m.r[3] = (u128)unit;
    return Matrix(m);
}

extern "C" void func_0032FE60(Object *self)
{
    bool visible = Length(SetY(self->size, self->sizeY)) > 0.0f;
    if (visible) {
        func_0033A950(self->slot, visible);
        Matrix local = Scale(SetY(self->size, self->sizeY));
        local.r[3] = SetW(SetY(self->position, self->height), 1.0f, local.r[2]);
        /* matching device: issue the store of the Z row first. */
        asm("" : "=m"(local.r[2]) : "m"(local.r[2]));
        Matrix world = self->link->model->transform * local;
        func_0033A404(self->slot, world);
        func_0033A9D8(self->slot);
    }
}
