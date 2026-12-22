#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0046328C();                    /* extern */
M2C_UNK func_004632AC();                    /* extern */
M2C_UNK func_00463258();           /* static */
M2C_UNK func_0046327C();           /* static */
extern M2C_UNK D_006A31D0;
extern M2C_UNK D_006A44F0;

void func_00462314(M2C_UNK **arg0)
{
  M2C_UNK **var_s0;
  s32 temp_t7;
  s32 temp_t7_2;
  if (var_s0)
  {
    var_s0 = arg0;
    *((void **) (((s8 *) var_s0) + 0)) = &D_006A44F0;
    func_0046327C(*((s32 *) (((s8 *) arg0) + 0x20)), *((s32 *) (((s8 *) var_s0) + 0x24)), 0);
    temp_t7 = *((s32 *) (((s8 *) var_s0) + 0x20));
    func_004632AC(temp_t7, ((s32) ((*((s32 *) (((s8 *) var_s0) + 0x28))) - temp_t7)) >> 4);
    func_00463258(*((s32 *) (((s8 *) var_s0) + 0x14)), *((s32 *) (((s8 *) var_s0) + 0x18)), 0);
    temp_t7_2 = *((s32 *) (((s8 *) var_s0) + 0x14));
    func_0046328C(temp_t7_2, ((s32) ((*((s32 *) (((s8 *) var_s0) + 0x1C))) - temp_t7_2)) >> 5);
    *((void **) (((s8 *) var_s0) + 0)) = &D_006A31D0;
    func_0041A3B0(var_s0);
  }
  else
  {
    var_s0 = arg0;
    *((void **) (((s8 *) arg0) + 0)) = &D_006A44F0;
    func_0046327C(*((s32 *) (((s8 *) arg0) + 0x20)), *((s32 *) (((s8 *) arg0) + 0x24)), 0);
    temp_t7 = *((s32 *) (((s8 *) var_s0) + 0x20));
    func_004632AC(temp_t7, ((s32) ((*((s32 *) (((s8 *) arg0) + 0x28))) - temp_t7)) >> 4);
    func_00463258(*((s32 *) (((s8 *) arg0) + 0x14)), *((s32 *) (((s8 *) arg0) + 0x18)), 0);
    temp_t7_2 = *((s32 *) (((s8 *) var_s0) + 0x14));
    func_0046328C(temp_t7_2, ((s32) ((*((s32 *) (((s8 *) arg0) + 0x1C))) - temp_t7_2)) >> 5);
    *((void **) (((s8 *) var_s0) + 0)) = &D_006A31D0;
    if (1)
    {
      func_0041A3B0(arg0);
    }
  }
}
