#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();
extern M2C_UNK D_006B3BC0;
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

Obj003513D0 *func_003513D0(void)
{
  Obj003513D0 *p;

  p = func_0041B800(0x30);
  p->v = D_00713230;
  p->a = 0;
  p->b = 0;
  p->c = 0;
  p->d = 0;
  p->e = 0;
  p->vt = &D_006B3BC0;
  return p;
}
