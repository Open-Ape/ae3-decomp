#include "common.h"
extern "C" {
extern void *operator_new(s32);
extern s32 Sound_construct(void *);
extern s32 Sound_createState(void *);
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
}

class Sound {
public:
    s32 BGM__LoadByExdb(const char *, bool, bool);
};

/* Loads a piece of background music by its name in the music table and returns its handle; with the flag its files are
 * read from the disc. */
extern "C" s32 bgm_load(const char *name, bool flag)
{
    if (D_006B3EB0 == 0) {
        void *p = operator_new(0x34);
        Sound_construct(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0) {
        Sound_createState(D_006B3EB0);
    }
    /* matching device: the local reference keeps the last call from becoming a tail jump. */
    const s32 &value = ((Sound *)D_006B3EB0)->BGM__LoadByExdb(name, flag, false);
    return value;
}
