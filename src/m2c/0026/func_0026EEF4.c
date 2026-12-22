#include "common.h"

extern void **D_00649728;
void _ZdlPv(void *);

/* The Japanese version collects records in memory: this function writes them to the file and closes it. In the later
   versions func_00517A90 does all of that. */
#ifdef VERSION_SCPS_15096
s32 sceWrite(s32, const void *, s32);
s32 sceClose(s32);

typedef struct {
    u8 records[64][6];
    s32 count;
    s32 file;
} RecordFile;

void func_0026EEF4(void) {
    RecordFile *p = D_00649728[14];
    sceWrite(p->file, p->records, p->count * 6);
    p->count = 0;
    RecordFile *done = D_00649728[14];
    if (done) {
        sceClose(done->file);
        _ZdlPv(done);
    }
    D_00649728[14] = 0;
}
#else
void func_00517A90(void *);

void func_0026EEF4(void) {
    void *p = D_00649728[14];
    if (p) {
        func_00517A90(p);
        _ZdlPv(p);
    }
    D_00649728[14] = 0;
}
#endif
