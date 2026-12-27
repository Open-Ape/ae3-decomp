#include "common.h"

extern u8 theFileSystem[];
extern s8 theFileSystemExists;

void *fileReader(void);
s32 FileReader_getFileHandle(void *, s32);
void FileSystem_construct(void *);
void FileSystem_setPaused(void *, s32 *, s32, s32);
void FileSystem_wait(void *, s32, s32, s32);
void FileSystem_release(void *, s32);
s32 Sg2ExSt_resume(void *);
s32 Sg2ExStAdpcmPlay(void *);
void Sg2ExSt_setSpeedPercent(void *, s32);
void Sg2ExSt_setVolume(void *, s32);

typedef struct {
    s32 state;
    s32 bank;
    s32 id;
    u8 pad0C[0x84];
    u8 stream[0x2E0];
    u8 active;
    u8 done;
    u8 pad372[2];
    s32 volume;
} Slot;

/* Starts the stream, or lets it go on after a pause; while it still loads, it will start by itself. */
s32 SoundStream_Hndl_play(Slot *s)
{
    s32 flags;

    switch (s->state) {
    case 10:
        flags = FileReader_getFileHandle(fileReader(), s->bank);
        if (!theFileSystemExists) {
            FileSystem_construct(theFileSystem);
            theFileSystemExists = 1;
        }
        FileSystem_setPaused(theFileSystem, &s->id, flags, 0);
        FileSystem_wait(theFileSystem, s->id, 1, 0);
        FileSystem_release(theFileSystem, s->id);
        if (Sg2ExSt_resume(s->stream))
            break;
        s->state = 9;
        return 1;
    case 0:
    case 1:
    case 2:
    case 3:
    case 11:
    case 12:
    case 13:
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        s->done = 1;
        return 1;
    default:
        if (Sg2ExStAdpcmPlay(s->stream)) {
            s->done = 1;
            return 1;
        }
        Sg2ExSt_setSpeedPercent(s->stream, 100);
        Sg2ExSt_setVolume(s->stream, s->volume);
        s->state = 9;
        return 1;
    }
    return 0;
}
