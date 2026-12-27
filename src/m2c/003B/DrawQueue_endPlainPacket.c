#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Closes a packet opened with DrawQueue_beginPlainPacket; room for a linking tag stays free at its end. No caller in
 * the game. */
s32 DrawQueue_endPlainPacket(void *arg0, s32 arg1)
{
  void *new_var;
  new_var = *((void **) (((s8 *) arg0) + 0x20));
  *((s32 *) (((s8 *) new_var) + 0xC)) = arg1;
  new_var = *((void **) (((s8 *) arg0) + 0x10));
  *((s32 *) (((s8 *) new_var) + 0x14)) = (s32) ((((u32) (((arg1 + 0x8F) & (~0x7F)) * 0x10)) >> 4) | 0x30000000);
  return 0;
}
