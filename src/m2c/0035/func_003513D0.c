#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();                       /* extern */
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

void func_003513D0(void)
{
  Obj003513D0 *p;
  Obj003513D0 *new_var2;
  Obj003513D0 *new_var;
  p = func_0041B800(0x30);
  p->vt = &D_006B3BC0;
  p->v = D_00713230;
  (new_var = p)->a = 0;
  p++;
  p--;
  if (1)
  {
    (new_var2 = new_var)->b = 0;
  }
  new_var2->d = 0;
  new_var2->e = 0;
  p->c = 0;
}
