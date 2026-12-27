#include "common.h"

/* Tells that a number is not one of the 48 voices. */
s32 Sg2Slot_isBadIndex(u32 arg0)
{
  int new_var;
  new_var = 0;
  return (arg0 < 0x30U) == new_var;
}
