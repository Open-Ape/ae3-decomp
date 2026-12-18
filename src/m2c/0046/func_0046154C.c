#include "common.h"
#include "m2c_macros.h"

void func_0010CEF4(char *, s32);
void func_0010D13C(void *, s32, s32, s32, s32);
extern M2C_UNK D_006BB3E0;
extern M2C_UNK D_006BB3F8;
extern M2C_UNK D_006BB410;
extern M2C_UNK D_006BB428;
extern M2C_UNK D_006BB440;
extern M2C_UNK D_006BCA00;
extern M2C_UNK D_006BCA18;
extern M2C_UNK D_006BCA30;

void func_0046154C(void *arg0, s32 arg1)
{
  if (arg1 == 0) {
    func_0010D13C(arg0 + 0x140, (s32)arg0, (s32)&D_006BB3E0, 0, 0x70);
    func_0010D13C(arg0 + 0x220, (s32)arg0, (s32)&D_006BB3F8, 0, 0x70);
    func_0010D13C(arg0 + 0x300, (s32)arg0, (s32)&D_006BB410, 0, 0x70);
    func_0010D13C(arg0 + 0x3E0, (s32)arg0, (s32)&D_006BB428, 0, 0x70);
  } else {
    func_0010D13C(arg0 + 0x140, (s32)arg0, (s32)&D_006BB440, 0, 0x70);
    func_0010D13C(arg0 + 0x220, (s32)arg0, (s32)&D_006BCA00, 0, 0x70);
    func_0010D13C(arg0 + 0x300, (s32)arg0, (s32)&D_006BCA18, 0, 0x70);
    func_0010D13C(arg0 + 0x3E0, (s32)arg0, (s32)&D_006BCA30, 0, 0x70);
  }
  func_0010CEF4(arg0 + 0x140, 1);
  func_0010CEF4(arg0 + 0x220, 1);
  func_0010CEF4(arg0 + 0x300, 1);
  func_0010CEF4(arg0 + 0x3E0, 1);
}
