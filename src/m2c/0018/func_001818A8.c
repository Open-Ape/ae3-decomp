#include "common.h"

void *func_00181858(s32);                           /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

void func_001818A8(void *arg0, s32 arg1)
{
  s32 var_t5;
  s32 var_t7;
  void *temp_t6;
  *((void **) (((s8 *) arg0) + 0)) = func_00181858(arg1);
  var_t5 = 0;
  var_t7 = 0 * 4;
  do
  {
    var_t7 = 4;
    var_t7 = var_t5 * var_t7;
    var_t5 += 1;
    *((s32 *) (((s8 *) (arg0 + var_t7)) + 0x1C)) = 0;
  }
  while (var_t5 < 0x10);
  temp_t6 = *((void **) (((s8 *) arg0) + 0));
  *((s32 *) (((s8 *) arg0) + 0x1C)) = (s32) (*((s32 *) (((s8 *) temp_t6) + 0x88)));
  *((s32 *) (((s8 *) arg0) + 0x20)) = (s32) (*((s32 *) (((s8 *) temp_t6) + 0x90)));
  *((s32 *) (((s8 *) arg0) + 0x24)) = (s32) (*((s32 *) (((s8 *) temp_t6) + 0x94)));
  *((s32 *) (((s8 *) arg0) + 0x28)) = (s32) (*((s32 *) (((s8 *) temp_t6) + 0x98)));
  *((s32 *) (((s8 *) arg0) + 0x2C)) = (s32) (*((s32 *) (((s8 *) temp_t6) + 0x9C)));
  *((s32 *) (((s8 *) arg0) + 0x30)) = (s32) (*((s32 *) (((s8 *) temp_t6) + 0xA0)));
  *((s32 *) (((s8 *) arg0) + 0x34)) = (s32) (*((s32 *) (((s8 *) temp_t6) + 0xA4)));
  *((s32 *) (((s8 *) arg0) + 0x38)) = (s32) (*((s32 *) (((s8 *) temp_t6) + 0xA8)));
  *((s32 *) (((s8 *) arg0) + 0x3C)) = (s32) (*((s32 *) (((s8 *) temp_t6) + 0xAC)));
  *((s32 *) (((s8 *) arg0) + 0x40)) = (s32) (*((s32 *) (((s8 *) temp_t6) + 0x8C)));
}
