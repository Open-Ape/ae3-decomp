#include "common.h"

typedef struct Vec { u128 v; } Vec;
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: multiply by the VU constant vector. */
register v4sf unit asm("vf0");
typedef struct Mat { v4sf r[4]; } Mat;
typedef struct Name { u128 a, b; } Name;
typedef struct Obj { u8 pad0[0x16C]; s32 table; } Obj;

void Matrix_construct(Mat *);
void EntityTransform_construct(Vec *);
void Octaword_fromText(Name *, const char *);
s32 EntityModel_getMarkMatrix(s32, Name *, Mat *);
extern char D_00718D88[];

/* The place on the giant Specter where the laser comes out; the default place if the model has no such mark. */
Vec *HugeSpecterEntity_getLaserStart(Vec *ret, Obj *o)
{
  Mat m;
  Name name;
  Matrix_construct(&m);
  EntityTransform_construct(ret);
  Octaword_fromText(&name, D_00718D88);
  /* matching device: keep the lookup result in t7 while returning the destination. */
  register s32 found asm("t7") = EntityModel_getMarkMatrix(o->table, &name, &m);

  if (!found)
  {
    return ret;
  }
  {
    v4sf acc = __builtin_mips5900_vmulbc(15, m.r[0], unit, 1, m.r[0]);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.r[1], unit, 2, m.r[1]);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.r[2], unit, 4, m.r[2]);
    ret->v = (u128)__builtin_mips5900_vmaddbc(15, acc, m.r[3], unit, 8, m.r[3]);
  }
  return ret;
}
