/* matching device: enable VU0 for the height difference. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Name;
/* The request holds a 32-byte name followed by four parameter words. */
typedef struct { Name name; s128 values; } Request;
extern const char D_0070C690[];
extern const Name D_0070C920;
void func_0031ADC4(s128 *, f32, f32);
s32 func_00350F54(Request *, const char *, s128 *);
/* The wrapper forwards the object returned by func_0031B15C. */
void *func_0032A434(void *);
void *func_0031AF8C(void *, Request *, s32, f32);
s32 func_00362178(Name *);
s128 func_0047DACC(s128, f32);
void func_003562D0(void *, s128, s128, f32, f32);
f32 func_0057F644(f32);
void func_003319A4(void *, s128, f32 (*)(f32), f32);

/* matching device: combine the new low half with the original upper lanes. */
static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: replace Y while preserving X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(p, p), lo);
}

void func_0032C224(u8 *self)
{
    struct { Request req; s128 params; Name key; } local;
    void *track = self + 0x70;
    s32 state = M2C_FIELD(self, s32 *, 0x3AC);
    if (state == 1) {
        M2C_FIELD(self, s32 *, 0x3AC) = 6;
        f32 duration = 0.4f;
        func_0031ADC4(&local.params, -1.0f, 25.0f);
        func_00350F54(&local.req, D_0070C690, &local.params);
        void *obj = func_0031AF8C(func_0032A434(self), &local.req, 5, 1.0f);
        M2C_FIELD(M2C_FIELD(obj, void **, 0x140), s32 *, 0x40) = state;
        __builtin_memcpy(&local.key, &D_0070C920, sizeof(Name));
        func_00362178(&local.key);
        s128 target = M2C_FIELD(self, s128 *, 0x6B0);
        f32 height = M2C_FIELD(self, f32 *, 0xBC);
        Vec point = (Vec)func_0047DACC(M2C_FIELD(self, s128 *, 0x80), height);
        Vec delta = __builtin_mips5900_vsub(15, (Vec)target, point, point);
        s128 start = SetY(M2C_FIELD(self, s128 *, 0x80), M2C_FIELD(self, f32 *, 0xBC));
        Words r = __builtin_mips5900_prot3w((Words)delta);
        f32 y;
        /* matching device: extract Y from the rotated vector. */
        asm("sll %0,%1,0" : "=r"(y) : "r"(r));
        func_003562D0(track, start, target, duration, y + 5.0f);
        s128 size = m2c_ee_vec4_bits(0.05f, 0.5f, 0.05f, 0);
        func_003319A4(self + 0x200, size, func_0057F644, duration);
    }
}
