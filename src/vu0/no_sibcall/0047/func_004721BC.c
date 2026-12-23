/* matching device: -fno-optimize-sibling-calls keeps the common epilogue. */
/* Position, direction and effect roles are inferred from the vector operations. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
void *_Znwj(u32);
void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
f32 func_001044B8(void *, s32);
s128 func_001063BC(s128);
s128 func_0010694C(s128, s128, f32);
void func_0010A73C(char *, s32);
void func_0010A744(char *, s32);
void func_0010CD14(void **);
void func_0010D080(void *, s128);
void func_0010D0BC(void *, s128);
void func_0010EFE0(u8 *, const char *);
void *EntityHandle_assign(void *, void *);
s32 func_0047439C(void *, s32);
void boss_HadouDan_construct(u8 *, s128, s128);
extern const char D_006BE8E0[];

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
    v4si xy = pack(11.0f, 0.0f);
    v4sf offset = (v4sf)__builtin_mips5900_ppacw(zw, xy);
    v4sf position = M2C_FIELD(self, v4sf *, 0xF0);
    return (s128)__builtin_mips5900_vadd(15, position, offset, position);
}

static inline s128 effectPosition(void *self)
{
    v4sf p = (v4sf)raised(self);
    v4sf direction = M2C_FIELD(self, v4sf *, 0x100);
    v4sf step = __builtin_mips5900_vmulf(15, direction, 5.0f, direction);
    return (s128)__builtin_mips5900_vadd(15, p, step, p);
}

void func_004721BC(void *self)
{
    u32 step;
    void *handle;
    void *panel;
    void *child;
    void *created;

    step = -1U;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        step = M2C_FIELD(self, u32 *, 0x60);
    }
    switch (step) {
    case 0:
        M2C_FIELD(self, _Bool *, 0x13A4) = 0;
        M2C_FIELD(self, _Bool *, 0x13A5) = 0;
        panel = self + 0x1380;
        M2C_FIELD(self, _Bool *, 0x13A6) = 0;
        M2C_FIELD(self, _Bool *, 0x13A7) = 0;
        M2C_FIELD(self, s32 *, 0x13A8) = 0;
        M2C_FIELD(self, s32 *, 0x13AC) = 0;
        M2C_FIELD(self, s32 *, 0x13B0) = 0;
        func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006BE8E0);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.1f;
        func_0010CD14(M2C_FIELD(self, void **, 0x5F0) + 0x1730);
        M2C_FIELD(M2C_FIELD(self, void **, 0x5F0), _Bool *, 0x17AB) = 1;
        func_0010A73C(panel, 1);
        func_0010A744(panel, 1);
        M2C_FIELD(self, _Bool *, 0x13A4) = 0;
        M2C_FIELD(self, _Bool *, 0x13A5) = 0;
        break;
    case 1:
        M2C_FIELD(self, s128 *, 0x100) = func_0010694C(
            M2C_FIELD(self, s128 *, 0x100), func_001063BC(M2C_FIELD(self, s128 *, 0xF0)), 0.3f);
        if (func_001044B8(self, 1) >= 0.3f) {
            func_00104470(self, 1);
            func_0010D080(M2C_FIELD(self, void **, 0x5F0) + 0x9A0, effectPosition(self));
            func_0010D0BC(M2C_FIELD(self, void **, 0x5F0) + 0x9A0, M2C_FIELD(self, s128 *, 0x100));
            func_0010CD14(M2C_FIELD(self, void **, 0x5F0) + 0x9A0);
        }
        break;
    case 2:
        M2C_FIELD(self, s128 *, 0x100) = func_0010694C(
            M2C_FIELD(self, s128 *, 0x100), func_001063BC(M2C_FIELD(self, s128 *, 0xF0)), 0.1f);
        func_0010D0BC(M2C_FIELD(self, void **, 0x5F0) + 0x9A0, M2C_FIELD(self, s128 *, 0x100));
        func_0010D080(M2C_FIELD(self, void **, 0x5F0) + 0x9A0, effectPosition(self));
        if (func_001044B8(self, 1) >= 1.4f) {
            func_00104470(self, 1);
        }
        break;
    case 3:
        created = _Znwj(0x300);
        boss_HadouDan_construct(created, raised(self), M2C_FIELD(self, s128 *, 0x100));
        M2C_FIELD(self, void **, 0x143C) = created;
        EntityHandle_assign(self + 0x1440, created);
        func_00104470(self, 1);
        func_0010CD14(M2C_FIELD(self, void **, 0x5F0) + 0x2330);
        func_0010CD14(M2C_FIELD(self, void **, 0x5F0) + 0x17B0);
        break;
    case 4:
        child = M2C_FIELD(self, void **, 0x143C);
        handle = self + 0x1440;
        if (M2C_FIELD(child, u8 *, 0x128) != 0) {
            EntityHandle_assign(handle, NULL);
            func_001043E8(self, 0xA, 1);
        } else if (M2C_FIELD(child, u8 *, 0x129) != 0) {
            EntityHandle_assign(handle, NULL);
            func_00104470(self, 1);
        }
        break;
    case 5:
        func_001043E8(self, func_0047439C(self, 0), 1);
        break;
    }
}
