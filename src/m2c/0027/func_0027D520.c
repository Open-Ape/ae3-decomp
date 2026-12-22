#include "common.h"

s32 func_0027D520(void *arg0)
{
  int new_var2;
  int new_var;
  int new_var3;
  void *temp_t5;
  temp_t5 = *((void **) (((s8 *) arg0) + 0x28));
  new_var = ((((s32) ((*((s32 *) (((s8 *) temp_t5) + 8))) - (*((s32 *) (((s8 *) temp_t5) + 4))))) >> 5) * 0xAAAAAAAB) + (((s32) ((*((s32 *) (((s8 *) temp_t5) + 0x48))) - (*((s32 *) (((s8 *) temp_t5) + 0x44))))) >> 7);
  new_var2 = (*((s32 *) (((s8 *) temp_t5) + 0x18))) - (*((s32 *) (((s8 *) temp_t5) + 0x14)));
  new_var3 = new_var + (((((s32) ((*((s32 *) (((s8 *) temp_t5) + 0x28))) - (*((s32 *) (((s8 *) temp_t5) + 0x24))))) >> 4) * 0xB6DB6DB7) + ((((s32) new_var2) >> 5) * 0xAAAAAAAB));
  return new_var3 + ((((s32) ((*((s32 *) (((s8 *) temp_t5) + 0x38))) - (*((s32 *) (((s8 *) temp_t5) + 0x34))))) >> 4) * 0xCCCCCCCD);
}
