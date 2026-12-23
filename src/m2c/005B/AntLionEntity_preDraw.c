#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack ZW first and keep it live while duplicating the scale into XY. */
static inline s128 UniformScale(f32 xyz, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(xyz));
    __asm__("ppacw %0,%1,%1" : "=r"(xy) : "r"(xyz), "r"(zw));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* Matrix rows and the rotation input follow the vector accesses in func_00359E74. */
typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;
void func_0028572C(s32, s128, s32, s128, s32, s32);
Matrix *func_00359E74(Matrix *, Vec);
void func_00441F40(void *);

void AntLionEntity_preDraw(u8 *p)
{
    Matrix copy, m;
    Vec dir = *(Vec *)(p + 0xE0);
    s128 scale = UniformScale(30.0f, 1.0f);
    func_00441F40(&m);
    copy = *func_00359E74(&m, dir);
    func_0028572C(1, *(s128 *)(p + 0xD0), (s32)&copy, scale, (s32)p, 100);
}
