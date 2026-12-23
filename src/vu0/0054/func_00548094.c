#include "common.h"
#include "m2c_macros.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

typedef struct { s128 a, b; } Name;
typedef struct { s128 x, y, z, w; } Matrix;
/* Inferred from the reads below. */
typedef struct {
    char name[0x20];
    s128 center, rotation, extent;
} Volume;
void func_0027242C();
void *func_002BD548();
Matrix *func_00359E74();
Name Octaword_fromText(const char *);
void func_00441F40();
void func_00548208();
char *strrchr(const char *, int);
char *strstr(const char *, const char *);
extern s32 D_00649D60;
extern M2C_UNK D_006A31D0;
extern char D_006FA920;
extern char D_006FA928;

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    b = __builtin_mips5900_vsub(15, a, b, b);
    return b;
}

static inline s128 mulX(s128 a, s128 b)
{
    Vec x = (Vec)a, y = (Vec)b;
    return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x);
}

static inline s128 maddY(s128 acc, s128 a, s128 b)
{
    Vec x = (Vec)acc, y = (Vec)a;
    return (s128)__builtin_mips5900_vmaddbc(15, x, y, (Vec)b, 2, y);
}

static inline s128 maddZ(s128 acc, s128 a, s128 b)
{
    Vec x = (Vec)acc, y = (Vec)a;
    return (s128)__builtin_mips5900_vmaddbc(15, x, y, (Vec)b, 4, y);
}

void func_00548094(s32 unused, Volume *volume)
{
    /* Local matrix, matrix copy at 0xC0, rotation at 0x100, name at 0x140. */
    u8 sp[0x160] __attribute__((aligned(16)));
    char *suffix;
    void *option;
    s128 rotation, center, extent;
    s128 x, y, z, w;
    Volume *found;
    Matrix *m;

    func_00441F40(sp);
    found = (Volume *)strstr((const char *)volume, &D_006FA920);
    if (found == volume) {
        if (strstr((const char *)found, &D_006FA928) != NULL) {
            suffix = strrchr((const char *)found, '_') + 1;
            func_00548208(sp + 0x40, suffix);
            func_0027242C(D_00649D60, sp + 0x40);
            rotation = found->rotation;
            func_00441F40(sp + 0x100);
            m = func_00359E74(sp + 0x100, rotation);
            x = m->x;
            M2C_FIELD(sp, s128 *, 0xC0) = x;
            y = m->y;
            option = ((M2C_FIELD(sp, s32 *, 0xB4) ^ 0x3F) != 0) ? NULL : sp + 0x50;
            M2C_FIELD(sp, s128 *, 0xD0) = y;
            z = m->z;
            M2C_FIELD(sp, s128 *, 0xE0) = z;
            w = m->w;
            M2C_FIELD(sp, s128 *, 0xF0) = w;
            M2C_FIELD(sp, s128 *, 0x0) = x;
            M2C_FIELD(sp, s128 *, 0x10) = y;
            M2C_FIELD(sp, s128 *, 0x20) = z;
            M2C_FIELD(sp, s128 *, 0x30) = w;
            extent = found->extent;
            center = found->center;
            Vec product = __builtin_mips5900_vmaddbc(15, (Vec)maddZ(maddY(mulX(x, extent), y, extent), z, extent), (Vec)w, (Vec)extent, 8, (Vec)extent);
            /* matching device: keep the product out of vf1. */
            asm("" : "+j"(product) : : "vf1");
            *(Name *)(sp + 0x140) = Octaword_fromText(suffix);
            Vec middle;
            /* matching device: the registers retail uses for the halved size and its factor. */
            register Vec half asm("vf1");
            register Vec factor asm("vf4") = __builtin_mips5900_vpromotef(0.5f);
            half = __builtin_mips5900_vmulbc(15, product, factor, 1, product);
            middle = (Vec)center;
            product = __builtin_mips5900_vmove(15, half, product);
            Vec high = add(middle, product);
            Vec low = sub(middle, half);
            func_002BD548(sp + 0x140, 0, (s128)high, (s128)low, option);
            M2C_FIELD(sp, M2C_UNK **, 0x40) = &D_006A31D0;
        }
    }
}
