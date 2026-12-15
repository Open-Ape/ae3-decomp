#include "common.h"

extern void *func_00102018(u32);
extern void *memset(void *, s32, u32);

void *func_00102B94(u32 n, u32 elem)
{
    u32 *d;
    void *mem;
    u32 size;
    u32 clearsize;
    u32 nclears;

    mem = func_00102018(n * elem);
    if (mem != NULL) {
        d = (u32 *)mem;
        size = d[-1];
        if (!(size & 2)) {
            clearsize = (size & ~3) - 4;
            nclears = clearsize / 4;
            if (nclears > 9) {
                memset(d, 0, clearsize);
            } else {
                d[0] = 0;
                d[1] = 0;
                d[2] = 0;
                if (nclears > 4) {
                    d[3] = 0;
                    d[4] = 0;
                    if (nclears > 6) {
                        d[5] = 0;
                        d[6] = 0;
                        if (nclears > 8) {
                            d[7] = 0;
                            d[8] = 0;
                        }
                    }
                }
            }
        } else {
            clearsize = (size & ~3) - 8;
            memset(d, 0, clearsize);
        }
    }
    return mem;
}
