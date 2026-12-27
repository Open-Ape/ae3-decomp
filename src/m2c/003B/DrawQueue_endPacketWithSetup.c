#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Finishes an aligned packet with a common setup packet: notes its end and moves the free place behind it, aligned to
 * 128 bytes. No caller. */
s32 DrawQueue_endPacketWithSetup(void *arg0, s32 arg1)
{
  void *new_var;
  new_var = (s8 *) (*((void **) (((s8 *) arg0) + 0x20)));
  *((s32 *) (new_var + 0x1C)) = arg1;
  *((s32 *) (((s8 *) (new_var = *((void **) (((s8 *) arg0) + 0x10)))) + 0x14)) = (s32) ((((u32) (2 * (((arg1 + 0x8F) & (~0x7F)) * 8))) >> 4) | 0x30000000);
  return 0;
}
