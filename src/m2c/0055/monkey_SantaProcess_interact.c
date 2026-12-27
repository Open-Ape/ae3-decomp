#include "common.h"
#include "m2c_macros.h"

M2C_UNK SnapWatch_update();
extern M2C_UNK monkey_SantaProcess_Step_Appear;

/* Follows the mark of the appearance while the Santa monkey appears, then passes the interaction step on to the inner
 * process. */
void monkey_SantaProcess_interact(void *arg0)
{
  s8 *new_var;
  s32 temp_t5;
  s32 var_t4;
  s32 var_t7;
  void **temp_t7;
  new_var = (s8 *) (&monkey_SantaProcess_Step_Appear);
  var_t4 = 0;
  temp_t5 = *((s32 *) (((s8 *) arg0) + 8));
  if (temp_t5 == (*((s32 *) (((s8 *) (&monkey_SantaProcess_Step_Appear)) + 0))))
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
    SnapWatch_update(arg0 + 0x20);
  }
  temp_t7 = *((void ***) (((s8 *) arg0) + 0x10));
  if (temp_t7 != 0)
  {
    (*((void (**)(void **)) (((s8 *) (*temp_t7)) + 0xC)))(temp_t7);
  }
}
