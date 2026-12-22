#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004F05A4();                    /* extern */
M2C_UNK func_004F05D8();           /* static */
extern M2C_UNK D_006AC898;
extern M2C_UNK D_006AE5A0;

void func_004F0538(void *arg0)
{
  s32 temp_t6;
  void *var_s0;
  var_s0 = arg0;
 do { } while (0);
  if (var_s0)
  {
    *((void **) (((s8 *) var_s0) + 0)) = &D_006AE5A0;
    func_004F05D8(*((s32 *) (((s8 *) arg0) + 4)), *((s32 *) (((s8 *) var_s0) + 8)), 0);
    temp_t6 = *((s32 *) (((s8 *) var_s0) + 4));
    func_004F05A4(temp_t6, ((((s32) ((*((s32 *) (((s8 *) var_s0) + 0xC))) - temp_t6)) >> 1) >> 3) * 0xAAAAAAAB);
    *((M2C_UNK **) (((s8 *) var_s0) + 0)) = &D_006AC898;
    return;
  }
  else
  {
    *((void **) (((s8 *) var_s0) + 0)) = &D_006AE5A0;
    func_004F05D8(*((s32 *) (((s8 *) arg0) + 4)), *((s32 *) (((s8 *) var_s0) + 8)), 0);
    temp_t6 = *((s32 *) (((s8 *) var_s0) + 4));
    func_004F05A4(temp_t6, ((((s32) ((*((s32 *) (((s8 *) var_s0) + 0xC))) - temp_t6)) >> 1) >> 3) * 0xAAAAAAAB);
    *((M2C_UNK **) (((s8 *) var_s0) + 0)) = &D_006AC898;
    return;
  }
}
