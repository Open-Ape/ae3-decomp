#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721BD0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721BF8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */
extern char D_00721C20[]; /* "SDPR2 ERR Call Undefine Function !!\n" */

typedef struct {
    u8 pad[0x24];
    void *callback;
} SdPr2Funcs;

typedef struct {
    SdPr2Funcs *funcs;
    u8 pad[0x20];
    s32 result;
    u8 pad2[0x4];
} SdPr2Slot;

extern SdPr2Slot D_00746218[];





static inline s32 OutOfRange(s32 v, s32 min, s32 max)
{
    if (v < min) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721BD0, v);
        return -1;
    }
    if (v > max) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721BF8, v);
        return -1;
    }
    return 0;
}


static inline s32 CheckFunc(void *p)
{
    if (p == 0) {
        if (sdpr2_getDebugOutput() == 1)
            printf(D_00721C20);
        return -1;
    }
    return 0;
}

s32 sdpr2_getDirectivity(s32 ch)
{
    SdPr2Funcs *f;

    if (OutOfRange(ch, 0, 63) == -1)
        return OutOfRange(ch, 0, 63);
    f = D_00746218[ch].funcs;
    if (CheckFunc(f) == -1)
        return CheckFunc(f);
    if (CheckFunc(f->callback) == -1)
        return CheckFunc(f->callback);
    return D_00746218[ch].result;
}
