#include "common.h"

s32 droppedGadget_getSlot(s32 arg0)
{
  int new_var;
  if (arg0 != 1)
  {
    new_var = 1;
    return ((arg0 ^ 2) != 0) ? (-new_var) : (1);
  }
  return 0;
}
