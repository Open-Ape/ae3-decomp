#include "common.h"
#include "m2c_macros.h"

void *operator_new();
extern M2C_UNK PlayerDummy_vtable;
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec003513D0;
extern Vec003513D0 D_00713230;

typedef struct {
    void *vt;
    s32 pad4[3];
    Vec003513D0 v;
    s32 a;
    s32 b;
    u8 c;
    u8 d;
    u8 e;
} Obj003513D0;

Obj003513D0 *PlayerDummy_create(void)
{
  Obj003513D0 *p;

  p = operator_new(0x30);
  p->v = D_00713230;
  p->a = 0;
  p->b = 0;
  p->c = 0;
  p->d = 0;
  p->e = 0;
  p->vt = &PlayerDummy_vtable;
  return p;
}
