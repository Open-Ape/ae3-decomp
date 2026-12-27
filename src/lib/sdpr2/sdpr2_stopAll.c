#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721AE0[];
extern char D_00721B00[];

typedef struct {
    u8 pad[0xC];
    void (*func)(s32);
} SdPr2Module;

extern SdPr2Module *D_0069C0B8[8];

static inline s32 RoundRange(s32 v, s32 min, s32 max)
{
    if (v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721AE0, v);
        v = min;
    } else if (v > max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721B00, v);
        v = max;
    }
    return v;
}

static inline s32 CheckPtr(void *p)
{
    if (p == 0)
        return -1;
    return 0;
}

s32 sdpr2_stopAll(s32 x)
{
    s32 i;

    x = RoundRange(x, 0, 1);
    for (i = 0; i < 8; i++) {
        SdPr2Module *m = D_0069C0B8[i];
        if (CheckPtr(m) != -1) {
            void (*f)(s32) = m->func;
            if (CheckPtr(f) != -1)
                f(x);
        }
    }
    return 0;
}
