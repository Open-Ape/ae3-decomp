#include "common.h"
#include "m2c_macros.h"

void *func_003327B0(void *, s32);
void func_0033A08C(void *);
void func_0033A270(void *, const void *, const void *, s32);
void func_0033BE88(void *, const void *, const void *, s32);
extern void *D_0069712C;
extern M2C_UNK D_006B1D88;
extern M2C_UNK D_0070A510;
extern M2C_UNK D_0070A518;

void func_00584F30(void *arg0, s32 arg1)
{
  s128 sp[2], sp20[2], sp40[2];
  s32 var_t6;
  M2C_UNK *new_var;
  void *temp_s2;
  void *temp_s3;
  func_003327B0(sp, (s32)&D_0070A510);
  temp_s2 = arg0 + 0x80;
  func_0033BE88(arg0, sp, sp, 0);
  temp_s3 = arg0 + 0xB4;
  *((s32 *) (((s8 *) arg0) + 0x6C)) = arg1;
  *((s32 *) (((s8 *) arg0) + 0x70)) = 0xD;
  *((_Bool *) (((s8 *) arg0) + 0x74)) = 0;
  *((_Bool *) (((s8 *) arg0) + 0x75)) = 0;
  *((_Bool *) (((s8 *) arg0) + 0x76)) = 0;
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006B1D88;
  *((s32 *) (((s8 *) arg0) + 0x78)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x7C)) = 0;
  func_0033A08C(temp_s2);
  func_0033A08C(temp_s3);
  var_t6 = 2;
  do
  {
    var_t6 -= 1;
  }
  while (var_t6 != (-1));
  *((_Bool *) (((s8 *) arg0) + 0x120)) = 0;
  /* matching device: finish initialization before publishing the object. */
  asm("" : "+r"(arg0) : : "memory");
  D_0069712C = arg0;
  func_003327B0(&sp20, (s32)&D_0070A510);
  new_var = &D_0070A518;
  func_0033A270(temp_s2, &sp20, &sp20, 1);
  func_003327B0(&sp40, (s32)new_var);
  /* matching device: take the first key address in a1. */
  register void *p asm("a1") = &sp40;
  /* matching device: pass the same address independently in a2. */
  register void *q asm("a2") = &sp40;
  /* matching device: retain both argument copies from the stack address. */
  __asm__("" : "+r"(q) : "r"(p));
  func_0033A270(temp_s3, p, q, 1);
}
