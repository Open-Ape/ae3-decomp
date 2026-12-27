#include "common.h"
#include "game/entity/AntLionEntity.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack ZW first and keep it live while duplicating the scale into XY. */
static inline s128 UniformScale(f32 xyz, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(xyz));
    __asm__("ppacw %0,%1,%1" : "=r"(xy) : "r"(xyz), "r"(zw));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* Matrix rows and the rotation input follow the vector accesses in Matrix_fromQuaternion. */
typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;
void collision_addBox(s32, s128, s32, s128, s32, s32);
Matrix *Matrix_fromQuaternion(Matrix *, Vec);
void Matrix_construct(void *);

void AntLionEntity_preDraw(AntLionEntity *p)
{
    Matrix copy, m;
    Vec dir = *(Vec *)&p->rotation;
    s128 scale = UniformScale(30.0f, 1.0f);
    Matrix_construct(&m);
    copy = *Matrix_fromQuaternion(&m, dir);
    collision_addBox(1, p->center, (s32)&copy, scale, (s32)p, 100);
}
