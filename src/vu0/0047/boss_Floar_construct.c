#include "m2c_ee_packed.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void boss_bossBase_construct_base(void *, const void *, s128, s32);
void func_001043E8(void *, s32, u8);
void func_0010D530(void *);
void func_0010D6D4(void *, void *, const void *, u8);
void func_0010E4CC(void *, void *, const void *, const void *, s32);
void func_0010EFE0(void *, const void *);
f32 func_0010F7A8(void *, s32, f32);
int func_0010F894(void *);
void *func_002410F8(void);
void func_00241200(void *, const void *, s32);
f32 func_002773D4(void *, s32, s32);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
f32 fastSin(f32);
f32 fastCos(f32);
void func_00441F40(void *);
void func_00443490(void *);
s128 func_0044BD3C(f32, f32, f32, f32);
extern s32 D_00631048;
extern s8 D_006310C4;
extern s32 boss_Floar_vtable;
extern s32 D_006BFE30;
extern s32 D_006C01F8;
extern s32 D_006C0310;
extern s32 D_006C0318;
extern s32 D_006C0338;
extern s32 D_006C0350;

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 matrix transform. */
static inline s128 transform(s128 x, s128 y, s128 z, s128 w, s128 point)
{
    v4sf v = (v4sf)point;
    v4sf sum = __builtin_mips5900_vmulbc(15, (v4sf)x, v, 1, (v4sf)x);
    sum = __builtin_mips5900_vmaddbc(15, sum, (v4sf)y, v, 2, (v4sf)y);
    sum = __builtin_mips5900_vmaddbc(15, sum, (v4sf)z, v, 4, (v4sf)z);
    return (s128)__builtin_mips5900_vmaddbc(15, sum, (v4sf)w, v, 8, (v4sf)w);
}

/* The angle and matrix roles are inferred from the paired trigonometric calls. */
void boss_Floar_construct(void *self, s32 index)
{
    struct { Name key; struct { s128 row[4]; } copy, matrix; } scratch;
    f32 cosine;
    f32 angle;
    f32 sine;
    s128 x;
    s128 zero;
    s128 z;
    s128 y;
    s128 pair;
    s128 w;
    s128 point;
    void *first;
    void *modelsAlt;
    void *models;
    void *second;
    void *other;
    void *object;

    pair = m2c_ee_ppacw_bits(0.0f, 0.0f);
    zero = m2c_ee_ppacw(pair, pair);
    first = self + 0x130;
    second = self + 0x1B0;
    scratch.key = Octaword_fromText((const char *)&D_006C0310);
    boss_bossBase_construct_base(self, &scratch.key, zero, 5);
    M2C_FIELD(self, s32 **, 0) = &boss_Floar_vtable;
    func_0010D530(first);
    func_0010D530(second);
    func_00443490(self + 0x230);
    func_0010D6D4(first, self, &D_006C0318, 0);
    func_0010D6D4(second, self, &D_006C01F8, 0);
    M2C_FIELD(self, s128 *, 0x240) = zero;
    M2C_FIELD(self, f32 *, 0x250) = 0.0f;
    if (index < 8) {
        object = _Znwj(0x1F0);
        scratch.key = Octaword_fromText((const char *)&D_006C0338);
        func_0010E4CC(object, self, &scratch.key, &D_00631048, 1);
        M2C_FIELD(self, void **, 0xE0) = object;
        models = func_002410F8();
        scratch.key = Octaword_fromText((const char *)&D_006C0338);
        func_00241200(models, &scratch.key, func_0010F894(M2C_FIELD(self, void **, 0xE0)));
        angle = 2.0f * ((f32) index * 0.3926991f);
        func_00441F40(&scratch.matrix);
        sine = fastSin(angle);
        cosine = fastCos(angle);
        x = m2c_ee_vec4_bits(cosine, 0.0f, -sine, 0.0f);
        y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
        z = func_0044BD3C(sine, 0.0f, cosine, 0.0f);
        w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
        point = m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 1.0f), pair);
        scratch.matrix.row[0] = x;
        scratch.matrix.row[1] = y;
        scratch.matrix.row[2] = z;
        scratch.matrix.row[3] = w;
        scratch.copy = scratch.matrix;
        M2C_FIELD(self, s128 *, 0x100) = transform(scratch.copy.row[0], scratch.copy.row[1], scratch.copy.row[2], scratch.copy.row[3], point);
    } else {
        other = _Znwj(0x1F0);
        scratch.key = Octaword_fromText((const char *)&D_006C0350);
        func_0010E4CC(other, self, &scratch.key, &D_00631048, 1);
        M2C_FIELD(self, void **, 0xE0) = other;
        func_0010EFE0(other, &D_006BFE30);
        modelsAlt = func_002410F8();
        scratch.key = Octaword_fromText((const char *)&D_006C0350);
        func_00241200(modelsAlt, &scratch.key, func_0010F894(M2C_FIELD(self, void **, 0xE0)));
    }
    func_0010EFE0(M2C_FIELD(self, void **, 0xE0), &D_006BFE30);
    func_0010F7A8(M2C_FIELD(self, void **, 0xE0), 0, func_002773D4(M2C_FIELD(self, void **, 0xE0), 0, 0));
    M2C_FIELD(M2C_FIELD(self, void **, 0xE0), s8 *, 0xAC) = 0;
    func_001043E8(self, 1, 1);
    D_006310C4 = 0;
}
