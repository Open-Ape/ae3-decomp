#include "common.h"
s32 _ZN5Sound15BGM__LoadByExdbEPKcbb(void *, const char *, u8, u8);
void *_Znwj(unsigned);
void Sound_createState(void *);
void Sound_construct(void *);
s32 SpuCache_isIdle(void *);
s32 SpuCache_isExchangedBack(void *);
void SpuCache_updateExchange(void *, s32);
void *string_assignCharsN(void *, const char *, u32);
s32 sceGsSyncV(s32);
u32 strlen(const char *);
extern void *D_00697F10;
extern void *D_006981D0;
/* matching device: weak binding prevents speculative loads in the branch delay slot. */
extern void *D_006B3EB0 __attribute__((weak));
extern u8 D_00744CD0[];

/* Loads the music of an area: first waits until the exchange of the sound cache is over, then loads the piece and
 * remembers its name. */
/* matching device: disable sibling calls and the first scheduling pass for the wait loop. */
s32 bgm_loadForArea(const char *name, u8 flag)
{
    /* matching device: reserve the sync argument in a0 before the branch. */
    register s32 zero asm("a0");
    s32 ready;
    s32 state;

    while (ready = SpuCache_isIdle(D_006981D0), zero = 0, !ready) {
        sceGsSyncV(zero);
        SpuCache_updateExchange(D_006981D0, 1);
    }
    state = SpuCache_isExchangedBack(D_006981D0);
    string_assignCharsN(D_00744CD0, name, strlen(name));
    if (!D_006B3EB0) {
        void *sound = _Znwj(0x34);
        Sound_construct(sound);
        D_006B3EB0 = sound;
    }
    if (!D_00697F10)
        Sound_createState(D_006B3EB0);
    return _ZN5Sound15BGM__LoadByExdbEPKcbb(D_006B3EB0, name, flag, state == 0);
}
