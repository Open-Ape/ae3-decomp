#include "common.h"

struct SemaParam {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    void *option;
};

extern s32 CreateSema(struct SemaParam *);
extern s32 D_006A1828;
extern s32 D_006A182C;
extern char D_0072B5D0[];
extern char D_0072B5E0[];

void _sceFsIobSemaMK(void) {
    struct SemaParam p;

    if (D_006A1828 == -1) {
        p.initCount = 1;
        p.option = D_0072B5D0;
        p.maxCount = 1;
        D_006A1828 = CreateSema(&p);
        p.option = D_0072B5E0;
        D_006A182C = CreateSema(&p);
    }
}
