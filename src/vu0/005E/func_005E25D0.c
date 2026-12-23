#include "common.h"

typedef struct Vec { u128 v; } Vec;
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: multiply by the VU constant vector. */
register v4sf unit asm("vf0");
typedef struct Mat { v4sf r[4]; } Mat;
typedef struct Name { u128 a, b; } Name;
typedef struct Obj { u8 pad0[0x16C]; s32 table; } Obj;

void func_00441F40(Mat *);
void func_00379864(Vec *);
void Octaword_fromText(Name *, const char *);
s32 func_0037EF48(s32, Name *, Mat *);
extern char D_00718D88[];

Vec *func_005E25D0(Vec *ret, Obj *o)
{
  Mat m;
  Name name;
  func_00441F40(&m);
  func_00379864(ret);
  Octaword_fromText(&name, D_00718D88);
  /* matching device: keep the lookup result in t7 while returning the destination. */
  register s32 found asm("t7") = func_0037EF48(o->table, &name, &m);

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
