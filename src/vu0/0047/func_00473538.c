/* Position, direction and effect roles are inferred from the vector operations. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef struct { u128 q[5]; } M5;

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
M5 *func_00105998(M5 *, const char *, u128, u128, s64);
s128 func_001063BC(s128);
void func_00108C44(void *, u128, s32, M5, f32);
void func_0010A73C(char *, s32);
void func_0010A744(char *, s32);
void func_0010CD64(void *, f32);
void func_0010D080(void *, s128);
void func_0010EFE0(u8 *, const char *);
s32 func_0047439C(void *, s32);
extern s64 D_006A2F28;
extern char D_006BE3D0[];
extern const char D_006BE478[];
extern const char D_006BF5E8[];

static inline v4si pack(f32 high, f32 low)
{
    v4si r;
    /* matching device: pack the two float lanes in EE registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(high), "r"(low));
    return r;
}

static inline s128 raised(void *self)
{
    v4si zw = pack(0.0f, 0.0f);
    v4si xy = pack(30.0f, 0.0f);
    v4sf offset = (v4sf)__builtin_mips5900_ppacw(zw, xy);
    v4sf position = M2C_FIELD(self, v4sf *, 0xF0);
    return (s128)__builtin_mips5900_vadd(15, position, offset, position);
}

static inline s128 effectPosition(void *self)
{
    v4sf p = (v4sf)raised(self);
    v4sf direction = M2C_FIELD(self, v4sf *, 0x100);
    v4sf step = __builtin_mips5900_vmulf(15, direction, 15.0f, direction);
    return (s128)__builtin_mips5900_vadd(15, p, step, p);
}

static inline s128 forward(void *self)
{
    v4sf direction = M2C_FIELD(self, v4sf *, 0x100);
    v4sf p = M2C_FIELD(self, v4sf *, 0xF0);
    v4sf step = __builtin_mips5900_vmulf(15, direction, 15.0f, direction);
    return (s128)__builtin_mips5900_vadd(15, p, step, p);
}

void func_00473538(void *self)
{
    s32 step = -1;
    char *panel;
    M5 record;
    s128 target;
    if (!M2C_FIELD(self, u8 *, 0x78) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        step = M2C_FIELD(self, s32 *, 0x60);
    }
    switch (step) {
    case 0:
        panel = self + 0x1380;
        func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006BE478);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 1.15f;
        func_0010D080(M2C_FIELD(self, void **, 0x5F0), forward(self));
        func_0010CD64(M2C_FIELD(self, void **, 0x5F0), 1.0f);
        func_0010D080(M2C_FIELD(self, void **, 0x5F0) + 0x2A0, effectPosition(self));
        func_0010CD64(M2C_FIELD(self, void **, 0x5F0) + 0x2A0, 0.9f);
        func_0010CD64(M2C_FIELD(self, void **, 0x5F0) + 0x2630, 0.9f);
        func_0010CD64(M2C_FIELD(self, void **, 0x5F0) + 0x26B0, 1.0f);
        func_0010CD64(M2C_FIELD(self, void **, 0x5F0) + 0x1260, 0.9f);
        /* matching device: retain the order of the panel arguments. */
        __asm__("" ::: "memory");
        func_0010A73C(panel, 0);
        func_0010A744(panel, 0);
        M2C_FIELD(self, _Bool *, 0x13A4) = 0;
        M2C_FIELD(self, _Bool *, 0x13A5) = 1;
        break;
    case 3:
        M2C_FIELD(self, _Bool *, 0x13A4) = 0;
        M2C_FIELD(self, _Bool *, 0x13A5) = 0;
        func_001043E8(self, func_0047439C(self, 0), 1);
        break;
    case 2:
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 1.0f;
        break;
    case 1: {
        /* matching device: pass the computed position through vf2. */
        register v4sf point asm("vf2") = (v4sf)forward(self);
        /* matching device: retain the chosen vector register before the call. */
        __asm__("" : "+j"(point));
        target = func_001063BC((s128)point);
        func_00105998(&record, D_006BF5E8, target, 0, D_006A2F28++);
        func_00108C44(self + 0xAE0, forward(self), (s32)self, record, 30.0f);
        func_00104470(self, 1);
        M2C_FIELD(self, _Bool *, 0x78) = 1;
        M2C_FIELD(self, char **, 0x74) = D_006BE3D0;
        break;
    }
    }
}
