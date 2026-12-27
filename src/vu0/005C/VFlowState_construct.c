/* matching device: -mvu0-use-vf1-vf31 preserves the vector scale and addition. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Name;

Name Octaword_fromText(const char *);
void EntityState_construct_base(void *, const Name *);
void Timer_set(f32 *, f32);
Vec randomDirectionInSpace(void);
extern int VFlowState_vtable;
extern char D_007168E0[];

/* matching device: pack the two pairs of float lanes */
static inline Vec make(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)(u128)__builtin_mips5900_ppacw(zw, xy);
}

void VFlowState_construct(u8 *p)
{
    Name name = Octaword_fromText(D_007168E0);
    EntityState_construct_base(p, &name);
    *(s32 *)(p + 0x40) = 0;
    *(void **)p = &VFlowState_vtable;
    *(f32 *)(p + 0x44) = 7.0f;
    *(f32 *)(p + 0x48) = 0.8f;
    *(_Bool *)(p + 0x60) = 0;
    Timer_set((f32 *)(p + 0x80), 0.0f);
    Vec v = randomDirectionInSpace();
    Vec value = __builtin_mips5900_vmulf(15, v, 1.3f, v);
    /* matching device: share the upper pair between the scale and the offset. */
    Words hi;
    __asm__("ppacw %0,%1,%2" : "=r"(hi) : "r"(1.0f), "r"(0.0f));
    Words low;
    __asm__("ppacw %0,%1,%2" : "=r"(low) : "r"(0.3f), "r"(1.3f));
    Vec scale = (Vec)(u128)__builtin_mips5900_ppacw(hi, low);

    *(Vec *)(p + 0x50) = value;
    Vec r = randomDirectionInSpace();
    Vec offset = (Vec)(u128)__builtin_mips5900_ppacw(hi, hi);
    r = __builtin_mips5900_vadd(15, r, offset, r);
    *(Vec *)(p + 0x70) = __builtin_mips5900_vmul(15, scale, r, r);
    *(Vec *)(p + 0x90) = make(0, 0, 0, 1);
    *(s32 *)(p + 0x84) = 0;
    *(s32 *)(p + 0xA0) = 0;
}
