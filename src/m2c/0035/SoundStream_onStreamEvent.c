#include "common.h"

typedef struct {
    s32 state;
    s32 bank;
    u8 pad08[0x374];
    s32 total;
    s32 count;
} Slot;

void *fileReader(void);
s32 FileReader_isFileReady(void *, s32);
void FileReader_readFile(void *, s32, s32, s32, s32);
Slot *Sg2ExSt_getUserData(s32);
void SoundStream_Hndl_endPlaying(Slot *);

/* Answers the sound library: reads the next piece of the file, says whether it is there and notes the end. */
s32 SoundStream_onStreamEvent(s32 id, s32 event, s32 arg2, s32 arg3)
{
    void *banks = fileReader();
    Slot *s = Sg2ExSt_getUserData(id);

    switch (event) {
    case 1:
        if (!FileReader_isFileReady(banks, s->bank))
            return -2;
        FileReader_readFile(banks, s->bank, arg2, arg3, 1);
        if (++s->count >= 4)
            s->total += arg3;
        break;
    case 4:
        if (s->state == 12) {
            s->state = 3;
            break;
        }
        SoundStream_Hndl_endPlaying(s);
        break;
    case 8:
        if (FileReader_isFileReady(banks, s->bank))
            return 0;
        return -2;
    case 16:
        if (FileReader_isFileReady(banks, s->bank)) {
            s->state = 8;
            return 0;
        }
        return -2;
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
    return 0;
}
