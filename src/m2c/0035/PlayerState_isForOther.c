#include "common.h"

s32 PlayerState_isForOther(void *arg0, void *arg1)
{
  s8 temp_t6;
  ;
  if (((*((s8 *) (((s8 *) arg1) + 0x29))) != 0) && ((*((s8 *) (((s8 *) arg1) + 0x29))) != (*((s8 *) (((s8 *) arg0) + 0x28)))))
  {
    *((s8 *) (((s8 *) arg1) + 0x29)) = (s8) (*((u8 *) (0x29 + ((s8 *) arg0))));
    return 1;
  }
  return 0;
}
