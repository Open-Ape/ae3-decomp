#include "common.h"

extern "C" u8 *func_00344D90__00343850(...) __asm__("func_00344D90");
extern "C" s32 func_0042C44C(s32, s32);

extern "C" s32 func_00343850(s32 arg0, s32 arg1, s32 arg2) {
  int new_var;
  new_var = (*((s32 *) (((u8 *) func_00344D90__00343850()) + 8))) + (arg2 * 0x160);
  return func_0042C44C((*((s32 *) (((u8 *) new_var) + 0x148))) + 9, arg1) == 0;
}
