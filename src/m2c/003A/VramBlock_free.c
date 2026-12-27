#include "common.h"

/* Marks a piece of video memory as free and removes the connection with the texture or palette that was in it. */
void VramBlock_free(void *arg0)
{
  s32 *temp_t7;
  void *new_var;
  temp_t7 = *((s32 **) (((s8 *) arg0) + 0x28));
  new_var = arg0;
  if (temp_t7 != 0)
  {
    *((s32 **) (((s8 *) new_var) + 0x28)) = (*temp_t7 = 0);
    if (1)
    {
    }
  }
  if (arg0)
  {
    *((s32 *) (((s8 *) new_var) + 0x20)) = (s32) (((*((s32 *) (((s8 *) new_var) + 0x20))) & (~0x111)) | 1);
  }
  else
  {
    *((s32 *) (((s8 *) new_var) + 0x20)) = (s32) (((*((s32 *) (((s8 *) new_var) + 0x20))) & (~0x111)) | 1);
  }
}
