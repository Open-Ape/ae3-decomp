/* Turns the camera slowly around its target while the scene waits. */
/* matching device: -mvu0-use-vf1-vf31 is the flag set of the neighbouring vector code. */
#include "common.h"

typedef long long Pair __attribute__((vector_size(16)));

struct Vec4;

extern "C" {
extern f32 D_0072F1CC; /* angle in radians */
extern void *D_006A5AA0; /* camera */
f32 sinf(f32);
f32 cosf(f32);
u128 simd_Vector_with(u128, s32, f32);
/* matching device: the matched definition declares the vector as s128. */
void cameraKeeper_setTarget(void *, u128);
}

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;

    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    Pair set(f32 value) const;
    void operator=(f32 value) const;
};

struct Vec4 {
    u128 q;

    Lane operator[](s32 i) { return Lane(this, i); }
};

inline void Lane::operator=(f32 value) const { vector->q = simd_Vector_with(vector->q, index, value); }

/* The first lane update is expanded in place; the others call the shared copy. Returns the mask of the kept lanes. */
inline Pair Lane::set(f32 value) const
{
    Pair mask = (Pair)(u128)0xFFFFFFFF;
    Pair word;
    /* matching device: take just the low word of the float. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the word and the mask into the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(16 - index * 4));
    Pair keep = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    vector->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)vector->q, keep), word);
    return keep;
}

extern "C" void studio_turnCamera(void)
{
    Vec4 offset;
    f32 x = -sinf(D_0072F1CC) * 10.0f;
    f32 z = -cosf(D_0072F1CC) * 10.0f;

    {
        Pair keep = offset[0].set(x);
        Lane height = offset[1];
        /* matching device: the height constant is held in the argument register. */
        register f32 y asm("$f12") = 8.0f;
        /* matching device: the mask stays live until the height is loaded, so the address of the constant gets t6. */
        asm("" : "+f"(y), "+r"(keep));
        offset.q = simd_Vector_with(offset.q, 1, y);
    }
    offset[2] = z;
    cameraKeeper_setTarget(D_006A5AA0, offset.q);

    /* matching device: t7 is busy while the limit is loaded, so the addresses of the last constants get t4, t6 and t7. */
    register s32 busy asm("$15");
    asm("" : "=r"(busy));
    f32 limit = 6.2794f;
    asm("" : "+f"(limit) : "r"(busy));
    if (D_0072F1CC >= limit)
        D_0072F1CC -= 6.28f;
    else
        D_0072F1CC += 0.0008f;
}
