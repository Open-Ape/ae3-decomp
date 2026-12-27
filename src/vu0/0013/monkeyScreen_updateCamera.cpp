#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 is the flag set of the neighbouring vector code. */

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
struct Vec4;

extern "C" {
/* matching device: vectors are passed as u128 and objects as untyped pointers; the matched definitions use s128, a char
   pointer or a plain word, and that of cameraKeeper_setFieldOfView leaves out the float. */
void cameraKeeper_select(void *, s32);
void cameraKeeper_setPosition(void *, u128);
void cameraKeeper_setTarget(void *, u128);
void cameraKeeper_setFieldOfView(void *, f32);
u128 castKeeper_getActorPosition(void *, s32);
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
}

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    f32 shared() const;
    void set(const Lane &other) const;
    void operator=(f32 value) const;
    void operator=(const Lane &other) const;
};

struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

/* The part of the controller state that is used here. */
struct Pad {
    s32 unk00[2];
    f32 unk08[3];
    f32 axis;
};

extern "C" {
extern Pad pads_states;
extern void *D_006A5AA0; /* camera */
extern void *D_006A5AA4; /* actor list */
extern s32 D_007307C4;
extern Vec4 D_007307E0;  /* actor position */
extern Vec4 D_00730840;  /* camera target */
extern Vec4 D_00730850;  /* camera start position */
extern Vec4 D_00730860;  /* camera end position */
extern f32 D_00730870;   /* how far the camera has moved, 0 to 1 */
}

inline Lane::operator f32() const
{
    u128 t;
    f32 f;
    /* matching device: shift the lane down to the low word and read it as a scalar. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline f32 Lane::shared() const { return simd_Vector_get(vector->q, index); }

inline void Lane::operator=(f32 value) const { vector->q = simd_Vector_with(vector->q, index, value); }

inline void Lane::operator=(const Lane &other) const { *this = other.shared(); }

inline void Lane::set(const Lane &other) const
{
    /* matching device: fixed registers, so that the mask is made before the lane is read. */
    register f32 value asm("$15") = other;
    register Pair mask asm("$14") = (Pair)(u128)0xFFFFFFFF;
    s32 count = 16 - index * 4;
    Pair word;

    /* matching device: extra uses of the mask that set the instruction order. */
    asm("" : "+r"(value) : "r"(mask));
    /* matching device: put the word and the mask into place in the quadword. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    asm("" : "+r"(word) : "r"(mask));
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(count));
    Pair keep = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    vector->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)vector->q, keep), word);
}

/* A vector with the four given lanes. */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the scalars without a move to the integer side in between. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* The point a fraction t of the way from a to b. */
static inline u128 lerp(const Vec4 &a, const Vec4 &b, f32 t)
{
    Vec from = (Vec)a.q, to = (Vec)b.q;
    Vec d = __builtin_mips5900_vsub(15, to, from, to);
    d = __builtin_mips5900_vmulf(15, d, t, d);
    return (u128)__builtin_mips5900_vadd(15, from, d, from);
}

/* Moves the camera between two points above the actor and aims it at the actor. */
extern "C" void monkeyScreen_updateCamera(u8 advance)
{
    Pad *pad = &pads_states;
    f32 zero = 0.0f;
    /* matching device: keeps zero in a register, and the shift counts 8 and 4 from the start. */
    asm("" : "+f"(zero) : "r"(8), "r"(4));
    /* matching device: fixed register for this address. */
    register Vec4 *aim asm("$18") = &D_00730840;
    cameraKeeper_select(D_006A5AA0, 0);
    D_007307E0.q = castKeeper_getActorPosition(D_006A5AA4, D_007307C4);
    D_00730840[0].set(D_007307E0[0]);
    (*aim)[1] = D_007307E0[1] + 8.0f;
    /* matching device: fixed register for this address. */
    register Vec4 *far asm("$19") = &D_00730860;
    (*aim)[2] = D_007307E0[2];
    D_00730850.q = D_00730860.q = MakeVec4(zero, zero, zero, zero);
    D_00730850[0] = D_007307E0[0];
    D_00730850[1] = D_007307E0[1] + 18.0f;
    D_00730850[2] = D_007307E0[2] + 30.0f;
    (*far)[0] = D_007307E0[0];
    (*far)[1] = D_007307E0[1] + 57.6f;
    (*far)[2] = D_007307E0[2] + 120.0f;
    if (advance) {
        D_00730870 = zero >? (D_00730870 + pad->axis * 0.02f);
        if (D_00730870 >= 1.0f) {
            D_00730870 = 1.0f;
        }
    }
    cameraKeeper_setPosition(D_006A5AA0, lerp(D_00730850, D_00730860, D_00730870));
    cameraKeeper_setTarget(D_006A5AA0, D_00730840.q);
    cameraKeeper_setFieldOfView(D_006A5AA0, 60.0f);
}
