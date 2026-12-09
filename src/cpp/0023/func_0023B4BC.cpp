#include "common.h"

extern s32 D_006EA048;
extern s32 D_006EA080;
extern "C" s32 func_0036EDAC(s32, s32 *, s32 *);
extern "C" s32 func_0036EDE8(s32);

extern "C" void func_0023B4BC(u8 *arg0, s32 arg1) {
  s32 temp_2;
  if ((*((s32 *) (((u8 *) arg0) + 8))) < arg1)
  {
    func_0036EDE8(*((s32 *) (((u8 *) arg0) + 0xC)));
    temp_2 = (*((s32 *) (((u8 *) arg0) + 0xC)) = func_0036EDAC(arg1 << 6, &D_006EA080, &D_006EA048));
    *((s32 *) (((u8 *) arg0) + 8)) = arg1;
  }
}
