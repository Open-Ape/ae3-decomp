#include "common.h"
#include "m2c_macros.h"

s32 vector_copy_String(s32, s32, s32, M2C_UNK);
M2C_UNK vector_destroyRange_String(s32, s32, M2C_UNK);

/* Empties the list of log texts; called when their joined text has been added to the answer of a command. */
void RemoteConsole_clearLogTexts(void *arg0)
{
  s32 temp_s0;
  void *temp_s1;
  s32 temp_s2;
  int new_var2;
  s8 *new_var;
  temp_s1 = *((void **) (((s8 *) arg0) + 8));
  new_var = (s8 *) temp_s1;
  temp_s0 = *((s32 *) (new_var + 0x124));
  temp_s2 = *((s32 *) (new_var + 0x120));
  vector_destroyRange_String(vector_copy_String(temp_s0, temp_s0, temp_s2, 0), (((((*((s32 *) (((s8 *) temp_s1) + 0x124))) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & (new_var2 = 0xFFFFFFFFFFFFFFFFu)) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu, 0);
  *((s32 *) (new_var + 0x124)) = (s32) ((*((s32 *) (new_var + 0x124))) - (((((s32) (temp_s0 - temp_s2)) >> 1) >> 1) * 4));
}
