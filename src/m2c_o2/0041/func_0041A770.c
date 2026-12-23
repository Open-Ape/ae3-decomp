#include "common.h"

extern s32 D_007696C0;
s32 *func_004244F0(void);
s32 *func_00424500(void);
s32 QueryIntrContext(void);
s32 GetThreadId(void);
void free(void *);

void func_0041A770(void *p)
{
    s32 id = D_007696C0;

    if (p != 0) {
        s32 *a = func_004244F0();
        s32 *b = func_00424500();

        if (id < 9 && b[id] != 0) {
            s32 idx = 0;

            if (QueryIntrContext() != 1) {
                idx = GetThreadId();
            }
            a[idx * 8 + id] = 0;
        }
        if (p != 0) {
            free(p);
        }
    }
}
