#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010D3DC(s32);                         /* extern */

void func_0010AEC0(void *arg0)
{
  int new_var;
  new_var = 0;
  func_0010D3DC(arg0 + 0x10);
  *((s32 *) (((s8 *) arg0) + 8)) = 0;
 do { *((s32 *) (((s8 *) arg0) + 0)) = new_var; *((s8 *) (((s8 *) arg0) + 4)) = 0; } while (new_var);
}
