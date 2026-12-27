#include "common.h"
#include "m2c_macros.h"

void *stage_getAreaName(void);
void Octaword_fromText(void *, const char *);
s32 SoundStream_open(const char *);
s32 SoundStream_close(u32);
s32 SoundStream_play(u32);
s32 SoundStream_setLoop(u32, s32);
s32 SoundStream_stop(u32, s32);
s32 SoundStream_setVolume(u32, s32);
f32 SoundConfig_scaleMgsMusicStream(s32, f32);
const char *MGSAlert_findMusic(void *, void *, s32);
s32 strcmp(const char *, const char *);
extern s32 D_006981A8;

/* Called every frame with 0 for calm or another number for alarm; changes the music if another piece belongs to the
 * state. */
void MGSAlert_chooseMusic(void *self, s32 index) {
    /* matching device: align both Name buffers for quadword copies. */
    u8 sp[0x40] __attribute__((aligned(16)));
    const char *name;
    s32 prev;
    s32 handle;
    void *source;

    source = stage_getAreaName();
    *(s128 *)sp = *(s128 *)source;
    *(s128 *)(sp + 16) = *(s128 *)(source + 16);
    name = MGSAlert_findMusic(self, sp, index);
    if ((name != NULL) && (strcmp(self + 0x10, name) != 0)) {
        prev = M2C_FIELD(self, s32 *, 0x30);
        if (prev != -1) {
            SoundStream_stop(prev, 1);
            SoundStream_close(M2C_FIELD(self, s32 *, 0x30));
            M2C_FIELD(self, s32 *, 0x30) = -1;
        }
        handle = SoundStream_open(name);
        M2C_FIELD(self, s32 *, 0x30) = handle;
        if (handle != -1) {
            SoundStream_play(handle);
            SoundStream_setVolume(M2C_FIELD(self, s32 *, 0x30), (s32) (SoundConfig_scaleMgsMusicStream(D_006981A8, 1.0f) * 100.0f));
            SoundStream_setLoop(M2C_FIELD(self, s32 *, 0x30), 1);
            Octaword_fromText((sp + 0x20), name);
            M2C_FIELD(self, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0x20);
            M2C_FIELD(self, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0x30);
        }
    }
}
