#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0x5C];
    s32 unk70;
} D_00742C48_t;

extern D_00742C48_t D_00742C48;
extern s32 MemoryManager_free(s32);
extern s32 sceSifFreeSysMemory(s32);

/* Gives back the memory for sound streams; called when the sound system is shut down. */
s32 SoundStream_free(void)
{
#ifndef VERSION_SCPS_15096
    MemoryManager_free(D_00742C48.unk70);
#endif
    return sceSifFreeSysMemory(D_00742C48.unk10);
}
