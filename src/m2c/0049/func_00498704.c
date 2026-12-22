#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 lo, hi; } Name;
s32 *_Znwj(M2C_UNK);
void func_00132930();
void func_0015A7C0();
void func_0015A830();
void func_0015A8A0();
void func_0015A910();
void func_0015A980();
void func_0015A9F0();
void *func_00208BF4(s32);
void *func_0020C378(Name *, Name *);
extern s32 *D_006A5A98;
extern Name D_006C5140;
extern Name D_006C5160;

s32 func_00498704(u8 *arg0)
{
  Name first, second;

  s32 *temp_v0;
  s32 *var_s0;
  s32 var_v0;
  var_s0 = (s32 *)(arg0 + 8);
  func_0015A7C0(var_s0);

  func_0015A8A0(var_s0);
  func_0015A910(var_s0);
  func_0015A980(var_s0);
  func_0015A9F0(var_s0);
  func_0015A830(var_s0);

  if (D_006A5A98 == 0)
  {
    temp_v0 = _Znwj(0x14);
    var_s0 = temp_v0;
    func_00132930(temp_v0);
    D_006A5A98 = var_s0;
    /* matching device: end the allocation block before reloading the singleton. */
    do { } while (0);
  }
  var_v0 = 0;
  if ((*D_006A5A98) == 0)
  {
    first.lo = D_006C5140.lo;
    first.hi = D_006C5140.hi;
    second.lo = D_006C5160.lo;
    second.hi = D_006C5160.hi;
#ifdef VERSION_SCPS_15096
    var_v0 = (s32)func_0020C378(&second, &first);
#else
    var_v0 = (s32)func_00208BF4((s32)func_0020C378(&first, &second));
#endif
  }
  return var_v0;
}
