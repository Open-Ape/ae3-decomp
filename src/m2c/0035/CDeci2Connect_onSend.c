#include "common.h"
#include "m2c_macros.h"

M2C_UNK deque_pushFrontAux_String();
M2C_UNK string_constructCopy();

/* Puts a line of text into the queue of what has to be sent to the development computer. */
void CDeci2Connect_onSend(void *arg0, void *arg1)
{
  void *new_var4;
  s32 *new_var3;
  s8 *new_var2;
  s32 *new_var;
  s32 temp_t5;
  s32 temp_t7;
  temp_t7 = *((s32 *) (((s8 *) arg0) + 0x40));
  new_var2 = ((s8 *) arg0) + 0x44;
  new_var = (s32 *) (((s8 *) arg0) + 0x40);
  new_var3 = (s32 *) new_var2;
  new_var4 = arg0 + 0x38;
  temp_t5 = temp_t7 - 4;
  if (temp_t7 != (*new_var3))
  {
    if (temp_t5 != 0)
    {
      string_constructCopy(temp_t5, arg1);
    }
    *((s32 *) (arg0 + 0x40)) = (s32) ((*new_var) - 4);
    return;
  }
  deque_pushFrontAux_String(new_var4, arg1);
}
