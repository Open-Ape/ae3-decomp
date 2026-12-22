extern void **D_00649728;
void func_00517A90(void *);
void _ZdlPv(void *);

#ifdef VERSION_SCPS_15096
#include "common.h"
s32 sceWrite(s32, const void *, s32);
s32 sceClose(s32);

/* Records are collected in memory and written to the file when it is closed. */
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
#else
void func_0026EEF4(void) {
    void *p = D_00649728[14];
    if (p) {
        func_00517A90(p);
        _ZdlPv(p);
    }
#endif
    D_00649728[14] = 0;
}
