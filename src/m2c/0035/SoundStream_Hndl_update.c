/* Per-frame state machine of a streamed sound (music or voice) slot. */
#include "common.h"

typedef struct Slot {
    s32 state;
    s32 bank;
    s32 id;
    s32 voice;
    char path[0x80];
    u8 stream[0x2E0];
    u8 active;
    u8 done;
    u8 pad372[2];
    s32 volume;
    u8 stop;
    u8 pad379[3];
    s32 x, y;
    s32 start, end;
    u8 file;
} Slot;

typedef struct Manager {
    s32 f0, f4, f8, fC, f10;
    u8 pad14[0x10];
#ifdef VERSION_SCPS_15096
    char gap24[8];
#else
    char archive[0x48];
#endif
    Slot *owner;
} Manager;

extern Manager D_00742C48;
void *fileReader(void);
#ifdef VERSION_SCPS_15096
s32 FileReader_openFile(void *, const char *);
#else
s32 FileReader_openFile(void *, const char *, s32, s32);
#endif
s32 FileReader_closeFile(void *, s32);
s32 FileReader_readFile(void *, s32, s32, s32, s32);
s32 FileReader_isFileReady(void *, s32);
s32 SoundStream_Hndl_open(Slot *, const char *);
s32 SoundStream_Hndl_play(Slot *);
s32 SoundStream_onStreamEvent(s32, s32, s32, s32);
s32 SoundStream_setCallback(void *);
void Sg2ExSt_clearWork(void *, s32);
s32 Sg2ExSt_open(void *, s32, s32, s32, s32, s32);
void Sg2ExSt_setUserData(void *, void *);
void Sg2ExSt_setVolume(void *, s32);
void Sg2ExSt_stop(void *);
void Sg2ExSt_startPreload(void *);
s32 Sg2ExSt_close(void *);
void Sg2ExSt_update(void *);

void SoundStream_Hndl_update(Slot *s) {
    void *banks = fileReader();
#ifndef VERSION_SCPS_15096
    const char *path;
#endif
    switch (s->state) {
    case 4:
        if (s->stop) {
            s->state = 0;
            break;
        }
        if (D_00742C48.owner && D_00742C48.owner != s)
            break;
#ifdef VERSION_SCPS_15096
        s->bank = FileReader_openFile(fileReader(), s->path);
#else
        path = D_00742C48.archive;
        if (!s->file)
            path = s->path;
        s->bank = FileReader_openFile(fileReader(), path, s->start, s->end);
#endif
        if (s->bank < 0) {
            s->state = 1;
            break;
        }
        D_00742C48.owner = s;
        s->state = 5;
        /* fall through */
    case 5:
        if (s->stop) {
            s->state = 0;
            D_00742C48.owner = NULL;
            break;
        }
        if (FileReader_readFile(banks, s->bank, s->voice, D_00742C48.f0, 0))
            s->state = 6;
        break;
    case 2:
        Sg2ExSt_close(s->stream);
        /* fall through */
    case 3:
        if (s->bank >= 0) {
            if (!FileReader_isFileReady(banks, s->bank))
                break;
            FileReader_closeFile(banks, s->bank);
            s->bank = -1;
        }
        SoundStream_setCallback(NULL);
        if (s->state == 3) {
            s->state = 0;
            D_00742C48.owner = NULL;
            break;
        }
        if (s->stop) {
            s->state = 0;
            D_00742C48.owner = NULL;
            break;
        }
        if (s->active) {
            s->state = 0;
            /* matching device: the loop note keeps the store ahead of both call arguments */
            while (0) {
            }
            SoundStream_Hndl_open(s, NULL);
            SoundStream_Hndl_play(s);
            Sg2ExSt_update(s->stream);
        } else {
            s->state = 13;
            D_00742C48.owner = NULL;
        }
        break;
    case 12:
    update:
        Sg2ExSt_update(s->stream);
        break;
    case 6:
        if (!FileReader_isFileReady(banks, s->bank))
            break;
        if (s->stop) {
            FileReader_closeFile(fileReader(), s->bank);
            s->bank = -1;
            D_00742C48.owner = NULL;
            s->state = 0;
            break;
        }
        Sg2ExSt_clearWork(s->stream, 0x38);
        if (Sg2ExSt_open(s->stream, s->voice, D_00742C48.f10, D_00742C48.fC, D_00742C48.f4, D_00742C48.f8) < 0)
            break;
        Sg2ExSt_setUserData(s->stream, s);
        SoundStream_setCallback(SoundStream_onStreamEvent);
        Sg2ExSt_startPreload(s->stream);
        s->state = 7;
        break;
    case 7:
        if (s->stop) {
            s->state = 12;
            Sg2ExSt_close(s->stream);
            break;
        }
        Sg2ExSt_update(s->stream);
        break;
    case 8:
        if (s->stop) {
            s->state = 12;
            Sg2ExSt_close(s->stream);
            break;
        }
        if (s->done)
            SoundStream_Hndl_play(s);
        Sg2ExSt_update(s->stream);
        break;
    case 9:
        if (!s->stop) {
            Sg2ExSt_setVolume(s->stream, s->volume);
            goto update;
        }
        /* fall through */
    case 11:
        s->state = 12;
        Sg2ExSt_stop(s->stream);
        Sg2ExSt_close(s->stream);
        break;
    case 10:
        if (s->stop) {
            s->state = 12;
            Sg2ExSt_stop(s->stream);
            Sg2ExSt_close(s->stream);
            break;
        }
        Sg2ExSt_update(s->stream);
        break;
    case 0:
    case 1:
    case 13:
        break;
    }
}
