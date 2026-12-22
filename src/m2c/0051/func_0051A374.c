#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(u32);                                  /* extern */
M2C_UNK (***func_00252E1C())(M2C_UNK, s128 *, M2C_UNK); /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
u32 func_0044E420(s32);                             /* extern */
M2C_UNK (***func_00510F9C(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK); /* extern */
M2C_UNK (***func_005112BC(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK); /* extern */
M2C_UNK (***func_00511374(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK); /* extern */
M2C_UNK (***func_0051BEFC(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK); /* extern */
M2C_UNK (***func_0051C050(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), s32, M2C_UNK))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK memmove(u32, u32, u32);                     /* extern */
extern M2C_UNK (*D_006A4438)(M2C_UNK **);

void func_0051A374(void *arg0, u32 arg1)
{
  u32 new_var;
  s32 var_s4;
  s32 var_s5;
  u32 temp_t6;
  u32 var_s1;
  u32 var_s2;
  u32 var_s3;
  void *var_s0;
  var_s0 = arg0;
  var_s2 = *((u32 *) (((s8 *) arg0) + 0));
  var_s3 = arg1;
  if (((u32) (((s32) ((*((s32 *) (((s8 *) arg0) + 8))) - var_s2)) >> 2)) < arg1)
  {
    var_s4 = *((s32 *) (((s8 *) arg0) + 4));
    new_var = var_s2;
    var_s5 = ((s32) (var_s4 - new_var)) >> 2;
    if (arg1 != 0)
    {
      var_s1 = func_0044E420(arg1 * 4);
    }
    else
    {
      var_s1 = 0;
    }
    memmove(var_s1, new_var, var_s4 - var_s2);
    temp_t6 = *((u32 *) (((s8 *) var_s0) + 0));
    if ((((s32) ((*((s32 *) (((s8 *) var_s0) + 8))) - temp_t6)) >> 2) != 0)
    {
      free(temp_t6);
    }
    *((u32 *) (((s8 *) var_s0) + 0)) = var_s1;
    *((s32 *) (((s8 *) var_s0) + 4)) = (s32) (var_s1 + (var_s5 * 4));
    *((s32 *) (((s8 *) var_s0) + 8)) = (s32) (var_s1 + (var_s3 * 4));
  }
}
