#include "common.h"
#include "m2c_macros.h"

s32 func_0029C260(s32, M2C_UNK);                    /* extern */
M2C_UNK func_002B4558(void *, M2C_UNK *);           /* extern */
M2C_UNK func_002B461C(void *, M2C_UNK *);           /* extern */
M2C_UNK func_002B49C8(void *, M2C_UNK *, f32);      /* extern */
extern M2C_UNK D_006F2E10;
extern M2C_UNK D_006F2E20;
extern M2C_UNK D_006F2E30;
extern M2C_UNK D_006F2E38;
extern M2C_UNK D_006F2E48;
extern M2C_UNK D_006F2E50;

void func_00535E1C(void *arg0, s32 arg1)
{
  f32 temp_f20;
  s32 temp_v0;
  M2C_UNK *new_var;
  s32 temp_v0_2;
  void *temp_s0;
  temp_f20 = (f32) arg1;
  temp_s0 = arg0 + 0x118;
  func_002B49C8(temp_s0, &D_006F2E10, temp_f20);
  func_002B49C8(temp_s0, &D_006F2E20, temp_f20);
  temp_v0 = func_0029C260(arg1, 0);
  if (arg1 == temp_v0)
  {
    func_002B4558(temp_s0, &D_006F2E30);
    func_002B4558(temp_s0, &D_006F2E38);
  }
  else
  {
    func_002B461C(temp_s0, &D_006F2E30);
    func_002B461C(temp_s0, &D_006F2E38);
    func_002B49C8(temp_s0, &D_006F2E30, (f32) temp_v0);
  }
  temp_v0_2 = func_0029C260(arg1, 1);
  if (arg1 == temp_v0_2)
  {
    if (1)
    {
      func_002B4558(temp_s0, &D_006F2E48);
      func_002B4558(temp_s0, &D_006F2E50);
    }
    return;
  }
  new_var = &D_006F2E50;
  func_002B461C(temp_s0, &D_006F2E48);
  func_002B461C(temp_s0, new_var);
  func_002B49C8(temp_s0, &D_006F2E48, (f32) temp_v0_2);
}
