#include "common.h"
#include "m2c_macros.h"

void func_0031BD94(void *, f32, f32);                      /* extern */
void func_0031C314(s32, void *);             /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
void func_0035179C(void *, s32, s64, void *, s32, s32, f32); /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern s32 D_00697CF8;
extern M2C_UNK D_006B2350;

void func_00329814(void *arg0, s64 arg1, f32 x, f32 y, f32 fparg2)
{
  u8 sp[16];
  M2C_UNK **temp_v0;
  M2C_UNK **var_s0;
  s32 manager;
  f32 var_f20;
  s32 new_var;
  s64 var_s2;
  void *var_s1;
  var_f20 = fparg2;
  var_s1 = arg0;
  var_s2 = arg1;
  func_0031BD94(sp, x, y);
  temp_v0 = func_0041B800(0x70);
  var_s0 = temp_v0;
  new_var = *((s32 *) (((s8 *) var_s1) + 0x80));
  func_0035179C(temp_v0, *((s32 *) (((s8 *) var_s1) + 4)), var_s2, sp, new_var, *((s32 *) (((s8 *) var_s1) + 0x84)), var_f20);
  *((void **) (((s8 *) var_s0) + 0x60)) = var_s1;
  manager = D_00697CF8;
  *((M2C_UNK **) (((s8 *) var_s0) + 0)) = &D_006B2350;
  func_0031C314(manager, var_s0);
}
