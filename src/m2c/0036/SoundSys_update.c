#include "common.h"

/* Weak (template static member, as in SoundSys::init): its loads may trap, so reorg annuls the slot. */
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
void *operator_new(s32 size);
void Sound_construct(void *p);
void Sound_createState(void *p);
void Sound_update(void *p);

/* Advances the sound system once per picture. */
void SoundSys_update(void)
{
    if (D_006B3EB0 == 0) {
        void *p = operator_new(0x34);
        Sound_construct(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0)
        Sound_createState(D_006B3EB0);
    Sound_update(D_006B3EB0);
}
