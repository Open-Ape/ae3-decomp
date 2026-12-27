#include "common.h"
extern "C" {
extern void *operator_new(s32);
extern s32 Sound_construct(void *);
extern s32 Sound_createState(void *);
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
extern s32 *Sound_loadBgmFromFiles(s32 arg0, s32 *arg1, u8 *arg2, u8 *arg3);
}

struct Result {
    s32 *p;
};

/* Loads background music from three given files instead of the music table; nothing in the game uses it. */
extern "C" Result bgm_loadFromFiles(s32 *arg0, u8 *arg1, u8 *arg2)
{
    Result r;

    if (D_006B3EB0 == 0) {
        void *p = operator_new(0x34);
        Sound_construct(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0) {
        Sound_createState(D_006B3EB0);
    }
    r.p = Sound_loadBgmFromFiles((s32)D_006B3EB0, arg0, arg1, arg2);
    return r;
}
