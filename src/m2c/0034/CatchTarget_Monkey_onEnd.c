#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);

/* Answers any pending parry as an ordinary escape when the catch action ends. */
void CatchTarget_Monkey_onEnd(void *arg0)
{
  void **new_var;
  ;
  if (1)
  {
    if ((*((s32 *) (((s8 *) (*(&arg0))) + 0x80))) != 0)
    {
      *((s32 *) (((s8 *) (*(&arg0))) + 0x7C)) = 0;
      if (1)
      {
        CatchTarget_Monkey_answerParry(arg0);
      }
    }
  }
}
