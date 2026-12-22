#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016612C();                            /* extern */
M2C_UNK func_001662E0(void *, void *);              /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_0049C5CC(void *, s128 *);              /* extern */
extern s128 D_006A5CD8;
extern M2C_UNK D_006A6188;
extern M2C_UNK D_006CE050;

void func_0016C8DC(void *arg0)
{
  u8 sp[0x20];
  s32 var_s2;
  void *var_s0;
  void *var_s1;
  var_s1 = arg0;
  func_0016612C(arg0);
  var_s2 = var_s1 + 8;
  *((M2C_UNK **) (((s8 *) var_s1) + 0)) = &D_006A6188;
  var_s0 = func_0041B800(0x40);
  func_0035AB88(sp, &D_006CE050);
  func_0049C5CC(var_s0, sp);
  *((s32 *) (((s8 *) var_s0) + 0x38)) = var_s2;
  *((s8 *) (((s8 *) var_s0) + 0x3C)) = 0;
  *((s8 *) (((s8 *) var_s0) + 0x3E)) = (*((s8 *) (((s8 *) var_s0) + 0x3D)) = 1);
  *((s128 **) (((s8 *) var_s0) + 0)) = &D_006A5CD8;
  *((s8 *) (((s8 *) var_s0) + 0x3F)) = 0;
  *((s8 *) (((s8 *) var_s1) + 8)) = 0;
  func_001662E0(var_s1, var_s0);
}
