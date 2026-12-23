#include "common.h"

extern s32 D_0069E688;
extern s32 D_007696B8[];
extern s32 D_007696C0;
extern void **func_004244F0(void);
extern s32 *func_00424500(void);
extern s32 QueryIntrContext(void);
extern s32 GetThreadId(void);

static inline void *getspecific(s32 key)
{
    void **values = func_004244F0();
    s32 *used = func_00424500();
    s32 tid;

    if (key >= 9 || used[key] == 0) {
        return 0;
    }
    tid = 0;
    if (QueryIntrContext() != 1) {
        tid = GetThreadId();
    }
    return values[tid * 8 + key];
}

void *__cxa_get_globals_fast(void)
{
    if (D_0069E688 != 0) {
        return getspecific(D_007696C0);
    }
    return D_007696B8;
}
