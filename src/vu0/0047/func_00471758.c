#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
f32 func_001044B8(void *, s32);
void func_00105710(void *, int, const char *);
typedef struct { u128 q[5]; } Effect;
Effect *func_00105998(Effect *, const char *, u128, u128, s64);
s128 func_001063BC(s128);
s128 func_00108830(void);
void func_00108C44(void *, u128, s32, Effect, f32);
void func_0010A73C(void *, int);
void func_0010A744(void *, int);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010D080(void *, s128);
void func_0010EFE0(void *, const char *);
int func_0010F894(void *);
void func_00441F40(void *);
s32 func_0047439C(void *, s32);
extern s64 D_006A2F28;
extern const char D_006BE918[];
extern const char D_006BEBC8[];
extern const char D_006BF4B0[];

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline s128 addVector(s128 a, s128 b)
{
    v4sf x = (v4sf)a, y = (v4sf)b;
    return (s128)__builtin_mips5900_vadd(15, x, y, x);
}

static inline s128 MakeVector(f32 x, f32 y, f32 z, f32 w) {
    v4si xy, zw;
    /* matching device: pack the first float pair */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second float pair */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* Inferred from the position copy, serial counter and effect call. */
void func_00471758(u8 *self) {
    s128 matrix[4], local[4], pos;
    Effect effect;
    s32 enabled;
    s128 direction;
    s32 mode;
    s64 serial;
    void *first;
    void *second;
    void *control;

    mode = -1;
    func_00441F40(matrix);
    if (M2C_FIELD(self, u8 *, 0x78) == 0) {
        if (!(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
            mode = M2C_FIELD(self, s32 *, 0x60);
        }
    }
    switch (mode) {
    case 0:
        first = self + 0x1380;
        func_0010EFE0(M2C_FIELD(self, void **, 0xE0), D_006BE918);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.45f;
        func_0010CD64(M2C_FIELD(self, u8 **, 0x5F0) + 0x13B0, 0.45f);
        func_0010CD64(M2C_FIELD(self, u8 **, 0x5F0) + 0x2430, 0.45f);
        M2C_FIELD(self, _Bool *, 0x13A4) = 0;
        M2C_FIELD(self, _Bool *, 0x13A5) = 1;
        M2C_FIELD(self, _Bool *, 0x7B) = 1;
        M2C_FIELD(self, f32 *, 0x7C) = 0.3f;
        func_0010A73C(first, 0);
        control = first;
        enabled = 0;
setControl:
        func_0010A744(control, enabled);
        break;
    case 2:
        M2C_FIELD(self, _Bool *, 0x13A4) = 0;
        M2C_FIELD(self, _Bool *, 0x13A5) = 0;
        M2C_FIELD(self, _Bool *, 0x1A1) = 0;
        func_001043E8(self, func_0047439C(self, 0), 1);
        break;
    case 1:
        func_00105710(local, func_0010F894(M2C_FIELD(self, void **, 0xE0)), D_006BEBC8);
        matrix[0] = local[0];
        matrix[1] = local[1];
        matrix[2] = local[2];
        matrix[3] = pos = local[3];

        direction = func_001063BC(pos);
        serial = D_006A2F28++;
        func_00105998(&effect, D_006BF4B0, direction, (u128)0, serial);
        func_00108C44(self + 0xAE0, pos, (s32)self, effect, 15.0f);
        if (func_001044B8(self, 1) >= 0.15f) {
            func_00104470(self, 1);
            second = self + 0x1380;
            M2C_FIELD(self, u8 *, 0x78) = (u8) mode;
            M2C_FIELD(self, s8 *, 0x1A1) = (s8) mode;
            M2C_FIELD(self, s32 *, 0x74) = 0;
            func_0010A73C(second, 1);
            control = second;
            enabled = 1;
            goto setControl;
        }
        break;
    }
    if (M2C_FIELD(self, u8 *, 0xAE4) != 0) {
        func_0010D080(M2C_FIELD(self, u8 **, 0x5F0) + 0x8C0,
                      addVector(func_00108830(), MakeVector(0.0f, 10.0f, 0.0f, 0.0f)));
        func_0010CD14(M2C_FIELD(self, u8 **, 0x5F0) + 0x8C0);
    }
}
