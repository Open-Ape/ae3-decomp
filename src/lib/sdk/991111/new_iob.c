#include "common.h"

typedef struct {
    s32 unk0;
    s32 mode;
    s32 unk8;
    s32 unkC;
} Iob;

extern s32 D_006A1828;
extern Iob D_0076D4C0[32];

s32 _sceFsIobSemaMK(void);
s32 WaitSema(s32);
s32 SignalSema(s32);

Iob *new_iob(void)
{
    Iob *p;

    _sceFsIobSemaMK();
    WaitSema(D_006A1828);
    for (p = D_0076D4C0; p < &D_0076D4C0[32]; p++) {
        if (p->mode == 0) {
            p->mode = 0x10000000;
            SignalSema(D_006A1828);
            return p;
        }
    }
    SignalSema(D_006A1828);
    return 0;
}
