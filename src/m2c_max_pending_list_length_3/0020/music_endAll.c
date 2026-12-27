/* matching device: a pending list length of 3 keeps the first packed store before the handle clear. */
#include "common.h"
#include "m2c_macros.h"

s32 SoundStream_close(u32);
s32 SoundStream_stop(u32, s32);
void bgm_unload(s32);
void bgm_stop(s32, u8);
void bgm_resume(s32);
void bgm_kill(s32);
void costumeBgm_stop(void);
s32 genieSongs_stopSelected(void);
void SpuCache_requestExchange(void **);
extern u8 preference_disable_bgm;
extern void *D_006477E8;
extern void **D_006981D0;

/* Stops and closes all music of the stage; called before the game goes to another stage or screen. */
void music_endAll(void)
{
    s128 slots[2];
    s32 handle;
    u8 *resource;
    void *channel;
    void *stream;
    void *player;

    resource = D_006477E8;
    handle = M2C_FIELD(resource, s32 *, 0x48);
    if (handle >= 0) {
        SoundStream_stop(handle, 1);
        SoundStream_close(M2C_FIELD(resource, s32 *, 0x48));
        M2C_FIELD(resource, s32 *, 0x48) = -1;
    }

    player = D_006477E8;
    if (M2C_FIELD(player, u8 *, 0x34) != 0) {
        bgm_stop(M2C_FIELD(player, s32 *, 0x30), 0);
        M2C_FIELD(player, s8 *, 0x34) = 0;
    }
    bgm_unload(M2C_FIELD(player, s32 *, 0x30));
    bgm_kill(M2C_FIELD(player, s32 *, 0x30));

    channel = D_006477E8;
    slots[1] = 0;
    slots[0] = 0;
    M2C_FIELD(player, s128 *, 0x10) = slots[0];
    M2C_FIELD(player, s32 *, 0x30) = 0;
    /* matching device: reload the high half from its stack slot. */
    __asm__("" : "+m"(slots[1]));
    M2C_FIELD(player, s128 *, 0x20) = slots[1];
    bgm_resume(M2C_FIELD(channel, s32 *, 0x40));
    genieSongs_stopSelected();
    M2C_FIELD(channel, s32 *, 0x40) = 0;
    /* matching device: release t7 before reloading the manager. */
    asm volatile("" ::: "t7");
    stream = D_006477E8;
    costumeBgm_stop();
    M2C_FIELD(stream, s32 *, 0x38) = 0;
    if (M2C_FIELD(stream, u8 *, 0x3C) != 0) {
        SpuCache_requestExchange(D_006981D0);
        M2C_FIELD(stream, u8 *, 0x3C) = 0U;
    }
    if (preference_disable_bgm == 0) {
        M2C_FIELD(D_006477E8, s32 *, 4) = 0;
    }
}
