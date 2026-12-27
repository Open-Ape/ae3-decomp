#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Finishes a packet that was written through the cache: notes its end and sets the free place behind it, aligned to
 * 128 bytes and uncached again. */
s32 DrawQueue_endPacket(void *arg0, s32 arg1)
{
  void *new_var;
  new_var = *((void **) (((s8 *) arg0) + 0x20));
  *((s32 *) (((s8 *) new_var) + 0x18)) = arg1;
  new_var = *((void **) (((s8 *) arg0) + 0x10));
  *((s32 *) (((s8 *) new_var) + 0x14)) = (s32) ((((u32) (((arg1 + 0x8F) & (~0x7F)) * 0x10)) >> 4) | 0x30000000);
  return 0;
}
