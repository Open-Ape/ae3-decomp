#include "common.h"

extern s32 sdpr2_getDebugOutput(void);
extern s32 printf(const char *, ...);
extern char D_00721BD0[]; /* "SDPR2 ERR OutOfRange (Under) !! %d\n" */
extern char D_00721BF8[]; /* "SDPR2 ERR OutOfRange (Over) !! %d\n" */
extern char D_00721C20[]; /* "SDPR2 ERR Call Undefine Function !!\n" */

typedef struct {
    u8 pad[0x14];
    void *fn14;
} SdPr2Funcs;

typedef struct {
    SdPr2Funcs *funcs;
    u8 pad[0x1C];
    s32 unk20;
    u8 pad2[0x8];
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

s32 sdpr2_getPitch(s32 ch)
{
    SdPr2Funcs *f;

    if (OutOfRange(ch, 0, 63) == -1)
        return OutOfRange(ch, 0, 63);
    f = D_00746218[ch].funcs;
    if (CheckFunc(f) == -1)
        return CheckFunc(f);
    if (CheckFunc(f->fn14) == -1)
        return CheckFunc(f->fn14);
    return D_00746218[ch].unk20;
}
