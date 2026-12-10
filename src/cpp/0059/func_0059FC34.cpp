#include "common.h"

extern s32 D_00697214;
extern s32 D_006B30B0;
extern "C" s32 _ZdlPv__0059FC34(void *) __asm__("_ZdlPv");
extern "C" s32 func_00165220(void *);
extern "C" s32 func_00332734__0059FC34(void *) __asm__("func_00332734");
extern "C" s32 func_00338A04__0059FC34(s32, s32) __asm__("func_00338A04");

extern "C" void func_0059FC34(u8 *arg0) {
  s32 temp_15;
  u8 *temp_17;
  *((s32 **) (((u8 *) arg0) + 0)) = &D_006B30B0;
  ;
  temp_15 = *((s32 *) (((u8 *) arg0) + 0x80));
  if (temp_15 != 0)
  {
    func_00338A04__0059FC34(temp_15, 0);
    *((s32 *) (((u8 *) arg0) + 0x80)) = 0;
  }
  func_00165220(arg0 + 0x8C);
  func_00165220(arg0 + 0x88);
  func_00165220(arg0 + 0x8C);
  D_00697214 = 0;
  func_00332734__0059FC34(arg0);
  _ZdlPv__0059FC34(arg0);
}
