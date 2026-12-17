#include "common.h"
#include "m2c_macros.h"

void *_Znwj(M2C_UNK);
void func_0031C628(void *, u32);
void func_003235D4(void *, s32, u32);
M2C_UNK **func_003244CC(void *, void *);
void func_003294B4();
void func_00344534(void *, s32);
s32 func_00350D00();
void func_003529DC();
void func_00580D84();
void func_00591400();
extern f32 D_00635488;
extern M2C_UNK D_00697160;
extern void **D_00697CF4;
extern M2C_UNK D_006B2568;
extern M2C_UNK D_006B3C88;

void func_0058EE64(void *arg0, s32 arg1)
{
  u8 sp[0x40] __attribute__((aligned(16)));
  void **temp_s2;
  void *temp_t7;
  u8 *temp_v0;
  func_003235D4(arg0, arg1, 1);
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006B2568;
  func_00580D84(arg0 + 0x30);
  *((s32 *) (((s8 *) arg0) + 0x54)) = 0;

  *((s32 *) (((s8 *) arg0) + 0x60)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x44)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x50)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x58)) = 0;
  *((M2C_UNK **) (((s8 *) arg0) + 0x4C)) = &D_00697160;
  *((f32 *) (((s8 *) arg0) + 0x5C)) = (f32) (D_00635488 * 20.0f);
  *((s32 *) (((s8 *) arg0) + 0x48)) = 2;
  *((M2C_UNK **) (((s8 *) arg0) + 0x40)) = &D_006B3C88;
  *((s128 *) (((s8 *) arg0) + 0x70)) = 0;
  func_0031C628(arg0 + 0x80, 2);
  func_003529DC(arg0 + 0x90, 5);
  *((s32 *) (((s8 *) arg0) + 0xA4)) = 0;
  *((s32 *) (((s8 *) arg0) + 0xA8)) = -1;
  *((s32 *) (((s8 *) arg0) + 0xB4)) = 0;
  func_00350D00(sp + 0x0, 5, 0);
  *((s128 *) (((s8 *) sp) + 0x20)) = *((s128 *) (((s8 *) sp) + 0x0));
  *((s128 *) (((s8 *) sp) + 0x30)) = *((s128 *) (((s8 *) sp) + 0x10));
  *((s32 *) (((s8 *) arg0) + 0x30)) = (s32)func_003244CC(arg0, sp + 0x20);
  func_00344534((void *)arg1, 1);
  func_003294B4(arg0);
  temp_s2 = *((void ***) (((s8 *) arg0) + 0xC));
  temp_v0 = _Znwj(0x140);
  func_00591400(temp_v0, arg1);
  *temp_s2 = temp_v0;
  *((s32 *)(((s8 *)arg0) + 0xB0)) = 0;
  *((s32 *)(((s8 *)arg0) + 0xAC)) = 0;
  temp_t7 = *((void **) (((s8 *) D_00697CF4) + 0xF0));
  *((f32 *) (((s8 *) arg0) + 0xB8)) = (f32) (*((f32 *) (((s8 *) temp_t7) + 0x4C)));
  *((f32 *) (((s8 *) arg0) + 0xBC)) = (f32) (*((f32 *) (((s8 *) temp_t7) + 0x34)));
  *((f32 *) (((s8 *) arg0) + 0xC0)) = (f32) (*((f32 *) (((s8 *) temp_t7) + 0x38)));
  *((f32 *) (((s8 *) arg0) + 0xC4)) = (f32) (*((f32 *) (((s8 *) temp_t7) + 0x3C)));
  *((f32 *) (((s8 *) arg0) + 0xC8)) = (f32) (*((f32 *) (((s8 *) temp_t7) + 0x40)));
}
