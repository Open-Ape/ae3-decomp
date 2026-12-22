#include "common.h"
#include "m2c_macros.h"
M2C_UNK _ZdlPv();
M2C_UNK func_001E8380();
M2C_UNK func_001F0268();
s32 func_00252B3C();
M2C_UNK func_00252B8C();
s32 func_00252C18();
s8 *func_00252E1C();
M2C_UNK func_0026D030();
M2C_UNK func_0026D0D0();
M2C_UNK func_0026DD4C();
M2C_UNK func_0026DDC8();
M2C_UNK func_0026DF68();
M2C_UNK func_00288530();
M2C_UNK func_002A8B74();
M2C_UNK func_002A8D84();
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
s32 func_003704E8();
s32 func_0037052C();
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
#else
extern u8 D_00647930;
#endif
extern void *D_006A3318;
extern void *D_006A331C;
extern M2C_UNK D_006F0AF0;
extern M2C_UNK D_006F0D90;
extern s8 D_006F1170;
extern s8 D_006F1190;
void func_0029B120(void *arg0)
{
  u8 sp[0x20] __attribute__((aligned(16)));
  M2C_UNK *var_s3;
  s8 *temp_v0;
  s8 *var_s0;
  s8 *var_s2;
  void *var_s1;
  var_s1 = arg0;
  var_s0 = var_s1 + 0xC;
  var_s3 = &(*((M2C_UNK *) (((s8 *) sp) + 0x10)));
  temp_v0 = func_00252E1C();
  var_s2 = temp_v0;
  func_0026DD4C(sp, func_00252B3C(var_s2, var_s0, func_00252C18(temp_v0), 0));
  func_0026D030(var_s3);
  func_0026DF68(sp);
  func_00252B8C(var_s2, var_s0);
  func_002A8D84(*((s8 **) (((s8 *) var_s1) + 0x114)));
  var_s0 = *((s8 **) (((s8 *) var_s1) + 0x114));
  if (var_s0 != 0)
  {
    func_002A8B74(var_s0);
    _ZdlPv(var_s0);
  }
  *((s8 **) (((s8 *) var_s1) + 0x114)) = 0;
  if (func_0037052C(*((s32 *) (((s8 *) var_s1) + 0x118))) & 0xFF)
  {
    func_001F0268(func_003704E8(*((s32 *) (((s8 *) var_s1) + 0x118))));
  }
  func_00288530(0x18);
  func_001E8380(&D_006F0D90);
  func_00252B8C(var_s2, &D_006F1170);
#ifdef VERSION_SCPS_15096
  if ((D_006354CC ^ 1) != 0)
#else
  if (D_00647930 == 0)
#endif
  {
    func_001E8380(&D_006F0AF0);
    func_00252B8C(var_s2, &D_006F1190);
  }
  if ((*((s32 *) (((s8 *) var_s1) + 0x8C))) == 1)
  {
    func_002ABCA0(D_006A3318, 1.0f, 0.08f);
    func_002B8354(D_006A331C, 1.0f, 0.08f);
  }
  func_0026D0D0(var_s3);
  func_0026DDC8(sp);
}
