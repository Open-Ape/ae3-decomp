#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Name;

void *_Znwj(u32);
v4sf randomDirectionInSpace(void);
Name Octaword_fromText(const char *);
f32 fastSin(f32);
f32 fastCos(f32);
void EntityState_construct_base(void *, const Name *);
void EntityState_changeTo(void *, void *);
void Timer_advance(f32 *, f32);
s128 simd_Vector_make(f32, f32, f32, f32);
void CannonEntity_fire(void *, s128);
extern s32 AimingState_vtable;
extern const char D_00716F08[];

static inline f32 Whole(f32 x)
{
    f32 r;
    /* matching device: order the constants before converting the period count in the FPU. */
    __asm__ volatile("" ::: "memory");
    __asm__ volatile("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 GetX(s128 a)
{
    f32 x;
    /* matching device: extract the low vector word. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(a));
    return x;
}

void FireingState_onUpdate(void *self)
{
    Name name;
    void *child;
    f32 shifted;
    f32 positive;
    f32 x;
    f32 angle;
    f32 radius;
    f32 raw;

    Timer_advance(self + 0x40, 1.0f);
    if (M2C_FIELD(self, f32 *, 0x40) > 3.0f) {
        CannonEntity_fire(M2C_FIELD(self, void **, 0x14), M2C_FIELD(self, s128 *, 0x50));
        child = _Znwj(0x50);
        radius = M2C_FIELD(M2C_FIELD(self, void **, 0x14), f32 *, 0xC0);
        name = Octaword_fromText(D_00716F08);
        EntityState_construct_base(child, &name);
        M2C_FIELD(child, s32 **, 0) = &AimingState_vtable;
        raw = GetX((s128)randomDirectionInSpace());
        if (raw < 0.0f) {
            shifted = raw - 3.1415927f;
            angle = shifted - Whole(shifted / 6.2831855f) * 6.2831855f + 3.1415927f;
        } else {
            positive = raw + 3.1415927f;
            angle = positive - Whole(positive / 6.2831855f) * 6.2831855f - 3.1415927f;
        }
        x = radius * fastCos(angle);
        M2C_FIELD(child, s128 *, 0x40) = simd_Vector_make(x, 0.0f, radius * fastSin(angle), 1.0f);
        EntityState_changeTo(self, child);
    }
}
