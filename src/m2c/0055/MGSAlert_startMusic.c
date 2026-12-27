#include "common.h"
#include "name_compare.h"

/* A 32-byte name precedes the handle returned by the lookup. */
typedef struct {
    u8 pad[0x10];
    s128 name[2];
    s32 handle;
} Object;

s32 SoundStream_open(const char *);
s32 SoundStream_play(u32);
s32 SoundStream_setLoop(u32, s32);
s32 SoundStream_setVolume(u32, s32);
f32 SoundConfig_scaleMgsMusicStream(s32, f32);
extern s32 D_006981A8;

/* Starts the stored music from the beginning, if there is a name. */
void MGSAlert_startMusic(Object *self)
{
    s32 empty = 0;
    s32 first = emptyNameAsm4(self->name[0]);
    const char *name = (const char *)self->name;
    if (first)
        empty = emptyNameAsm4(self->name[1]) != 0;

    if (!(empty & 0xFF)) {
        s32 handle = SoundStream_open(name);
        self->handle = handle;
        if (handle != -1) {
            SoundStream_play(handle);
            SoundStream_setVolume(self->handle, (s32)(SoundConfig_scaleMgsMusicStream(D_006981A8, 1.0f) * 100.0f));
            SoundStream_setLoop(self->handle, 1);
        }
    }
}
