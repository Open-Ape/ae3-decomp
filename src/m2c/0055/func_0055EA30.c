#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031522C();                         /* extern */
extern M2C_UNK D_007052D0;

void func_0055EA30(void *arg0)
{
  s8 *new_var;
  s32 temp_t5;
  s32 var_t4;
  s32 var_t7;
  void **temp_t7;
  new_var = (s8 *) (&D_007052D0);
  var_t4 = 0;
  temp_t5 = *((s32 *) (((s8 *) arg0) + 8));
  if (temp_t5 == (*((s32 *) (((s8 *) (&D_007052D0)) + 0))))
  {
    if ((*((s32 *) (((s8 *) arg0) + 0xC))) != (*((s32 *) (new_var + 4))))
    {
      var_t7 = 0 & 0xFF;
      if (temp_t5 == 0)
      {
        goto block_3;
      }
    }
    else
    {
      block_3:
      var_t4 = 1;

      goto block_4;
    }
  }
  else
  {
    block_4:
    ;

  }
  if ((var_t4 & 0xFF) != 0)
  {
    func_0031522C(arg0 + 0x20);
  }
  temp_t7 = *((void ***) (((s8 *) arg0) + 0x10));
  if (temp_t7 != 0)
  {
    (*((void (**)(void **)) (((s8 *) (*temp_t7)) + 0xC)))(temp_t7);
  }
}
