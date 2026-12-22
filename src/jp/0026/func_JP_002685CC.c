/* Writes the collected pad records (6 bytes each) to the recording file and starts the buffer again. */
#ifdef VERSION_SCPS_15096
#include "common.h"

typedef struct {
    u16 record[64][3]; /* 0x000 */
    s32 count;         /* 0x180 */
    s32 file;          /* 0x184 */
} PadRecorder;

typedef struct {
    u8 unk00[0x38];
    PadRecorder *recorder;
} PadOwner;

extern PadOwner *D_00649728;

s32 sceWrite(s32 file, const void *data, s32 size);

void func_JP_002685CC(void) {
    PadRecorder *recorder = D_00649728->recorder;

    sceWrite(recorder->file, recorder, recorder->count * 6);
    recorder->count = 0;
}
#endif
