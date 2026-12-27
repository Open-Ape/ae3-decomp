#include "common.h"

/* Initializes the shared file system on first use with no devices or paths selected and cache updates enabled. */
void FileSystem_construct(void *arg0)
{
  *((s8 *) (((s8 *) arg0) + 0x3EC)) = 1;
  *((s8 *) (((s8 *) arg0) + 0)) = 0;
  *((s32 *) (((s8 *) arg0) + 4)) = 0;
  *((s32 *) (((s8 *) arg0) + 8)) = 0;
  *((s32 *) (((s8 *) arg0) + 0xC)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x14)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x15C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x2A4)) = 0;
  *((s8 *) (((s8 *) arg0) + 0x3ED)) = 0;
}
