#include "common.h"

extern s32 D_0069E61C;

/* Hands out a new index for user data in streams; no caller is known. */
s32 std_ios_base_xalloc(void)
{
  long long temp_v0;
  temp_v0 = D_0069E61C + 4;
  D_0069E61C += 1;
  return temp_v0;
}
