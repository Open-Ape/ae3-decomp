#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
void *func_0041B800();                       /* extern */
extern M2C_UNK D_006B13E0;

/* HAND */

void func_00315940(s32 arg0, s32 arg1)
{
  s32 *p = func_0041B800(0x14);
  arg1++;
  arg1--;
  p[0] = (s32) (&D_006B13E0);
  p[1] = arg0;
  p[4] = arg1;
  p[3] = 0;
  p[2] = 0;
}
