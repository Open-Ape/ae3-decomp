#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                        /* extern */
M2C_UNK func_004F05A4();                    /* extern */
M2C_UNK func_004F05D8();           /* static */
extern M2C_UNK D_006AC898;
extern M2C_UNK D_006AE5A0;

typedef struct { u8 x[48]; } E;
typedef struct { void *vt; E *b; E *e; E *c; } V;

void func_004F04C8(V *arg0)
{
  E *new_var;
  E *new_var3;
  E *new_var2;
  V *var_s0 = arg0;
  var_s0->vt = &D_006AE5A0;
  new_var = arg0->b;
  new_var2 = new_var;
  new_var3 = var_s0->e;
  func_004F05D8(new_var2, new_var3, 0);
  func_004F05A4(var_s0->b, var_s0->c - var_s0->b);
  var_s0->vt = &D_006AC898;
  func_0041A3B0(var_s0);
}
