#include "common.h"
#include "m2c_macros.h"

/* matching device: VU registers hold the blend. With -fno-strict-aliasing
 * the last position is read again after writing the interpolated value. */
typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 low, high; } Name;

void *_Znwj(u32);
void func_0035AB88(Name *, const char *);
void func_00378100(void *, const Name *);
void func_003781D0(void *, void *);
void func_0037A6DC(f32 *, f32);
void func_0037A738(f32 *, f32);
extern u8 D_006B4210[];
extern const char D_007158C8[];

static inline f32 magnitude(f32 v)
{
    f32 r;
    /* matching device: take the absolute value on the EE FPU. */
    __asm__("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

void func_005BB7EC(void *self)
{
    Name key;

    func_0037A738(self + 0x44, 1.0f);
    if (M2C_FIELD(self, f32 *, 0x44) > 0.5f) {
        f32 weight = M2C_FIELD(self, f32 *, 0x40);
        void *owner = M2C_FIELD(self, void **, 0x14);
        Vec *end = M2C_FIELD(owner, Vec **, 0x3E0);
        Vec *start = M2C_FIELD(owner, Vec **, 0x3E4);
        Vec to = *end;
        Vec from = *start;

        weight += (1.0f - weight) * 0.030000027f;
        f32 left = 1.0f - weight;
        f32 error = magnitude(left);
        Vec weightedEnd = __builtin_mips5900_vmulf(15, to, weight, to);
        M2C_FIELD(self, f32 *, 0x40) = weight;
        Vec weightedStart = __builtin_mips5900_vmulf(15, from, left, from);
        M2C_FIELD(owner, Vec *, 0x3F0) = __builtin_mips5900_vadd(15, weightedStart, weightedEnd, weightedStart);

        if (error < 0.01f) {
            M2C_FIELD(owner, s128 *, 0x3F0) = *(s128 *)end;
            void *object = _Znwj(0x50);
            func_0035AB88(&key, D_007158C8);
            func_00378100(object, &key);
            *(void **)object = D_006B4210;
            func_0037A6DC(object + 0x40, 0.0f);
            func_003781D0(self, object);
        }
    }
}
