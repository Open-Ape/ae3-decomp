#include "common.h"

void func_0033A9D8(void *);                      /* extern */
void func_00344644(s32, void *, s32);        /* extern */
void func_00329D0C(void *);                     /* static */

void func_00329CB4(void *arg0)
{
  void *self;
  void *new_var;
  void *sub = ((u8 *) arg0) + 0x80;
  func_00344644(*((s32 *) (((s8 *) arg0) + 0x6C)), new_var = *((void **) (((s8 *) arg0) + 4)), 8);
  ;
  func_00344644(*((s32 *) (((s8 *) arg0) + 0x6C)), sub, 7);
  func_0033A9D8(sub);
  func_00329D0C(arg0);
}
