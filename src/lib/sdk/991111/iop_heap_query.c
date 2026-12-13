#include "common.h"
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int D_006A1834;
extern u8 D_0076D7C0[];
extern u32 D_0076D800[];
extern u32 D_0076D840[];
typedef struct { void *address; char path[252]; } IopFileRequest;
extern IopFileRequest D_0076D880;

u32 sceSifQueryBlockTopAddress(u32 address)
{
    if (D_006A1834 < 0)
        return 0;
    D_0076D840[0] = address;
    if (sceSifCallRpc(D_0076D7C0, 8, 0, D_0076D840, 4, D_0076D800, 4, 0, 0) < 0)
        return 0xffffffffu;
    return D_0076D800[0];
}

u32 sceSifQueryBlockSize(u32 address)
{
    if (D_006A1834 < 0)
        return 0;
    D_0076D840[0] = address;
    if (sceSifCallRpc(D_0076D7C0, 9, 0, D_0076D840, 4, D_0076D800, 4, 0, 0) < 0)
        return 0xffffffffu;
    return D_0076D800[0];
}

int sceSifLoadIopHeap(const char *path, void *address)
{
    int i;
    if (D_006A1834 < 0)
        return 0;
    for (i = 0; i < 252; ++i) {
        if ((D_0076D880.path[i] = path[i]) == 0)
            break;
    }
    if (i == 252) {
        D_0076D880.path[251] = 0;
        i = 251;
    }
    D_0076D880.address = address;
    D_0076D880.path[251] = 0;
    if (sceSifCallRpc(D_0076D7C0, 3, 0, &D_0076D880, i + 5, D_0076D800, 4, 0, 0) < 0)
        return -1;
    return D_0076D800[0];
}
