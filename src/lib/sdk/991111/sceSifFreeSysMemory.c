#include "common.h"

extern s32 D_006A1834;
extern s32 D_0076D7C0[];
extern s32 D_0076D800;
extern s32 D_0076D840;
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 sceSifFreeSysMemory(s32 arg0) {
    if (D_006A1834 < 0) {
        return 0;
    }
    D_0076D840 = arg0;
    if (sceSifCallRpc(D_0076D7C0, 2, 0, &D_0076D840, 4, &D_0076D800, 4, 0, 0) < 0) {
        return -1;
    }
    return D_0076D800;
}
