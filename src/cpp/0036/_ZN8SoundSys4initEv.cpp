#include "common.h"
extern "C" {
extern s32 sound_setEffectRange(f32);
extern void *operator_new(s32);
extern s32 Sound_construct(void *);
extern s32 Sound_createState(void *);
extern s32 Sound_init(void *);
extern s32 SoundSys_doNothingInInit(void);
extern void *MemoryManager_allocate(void *, const char *, const char *);
/* The sound manager singleton. Weak (likely a template static member): its loads may trap, which makes
   reorg annul the bnezl slot like retail. */
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
extern void *D_00697F38;
extern void *D_00697F24;
extern void *D_00697F28;
extern void *D_00697F30;
extern void *D_00697F2C;
}

class SoundSys {
public:
    static void init();
};

void SoundSys::init()
{
    sound_setEffectRange(220.0f);
    if (D_006B3EB0 == 0) {
        void *p = operator_new(0x34);
        Sound_construct(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0) {
        Sound_createState(D_006B3EB0);
    }
    Sound_init(D_006B3EB0);
    SoundSys_doNothingInInit();
    D_00697F24 = MemoryManager_allocate(D_00697F38, "stage *.hd will be stored.", __PRETTY_FUNCTION__);
    D_00697F28 = MemoryManager_allocate(D_00697F38, "area *.hd will be stored.", __PRETTY_FUNCTION__);
    D_00697F30 = MemoryManager_allocate(D_00697F38, "pc_costume *.hd will be stored.", __PRETTY_FUNCTION__);
    D_00697F2C = MemoryManager_allocate(D_00697F38, "mgs_saru *.hd will be stored.", __PRETTY_FUNCTION__);
}
