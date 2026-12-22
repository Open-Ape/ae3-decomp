#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
M2C_UNK **func_0041B800();           /* extern */
extern M2C_UNK D_006B1840;

/* HAND */

void *func_00318578(void *arg0, void *arg1)
{
  s32 *p = (s32 *)func_0041B800(0xC);
  /* matching device: keep the second argument in s0 across the allocation. */
  arg1++;
  arg1--;
  p[0] = (s32) (&D_006B1840);
  p[2] = (s32)arg1;
  p[1] = (s32)arg0;
  return p;
}
