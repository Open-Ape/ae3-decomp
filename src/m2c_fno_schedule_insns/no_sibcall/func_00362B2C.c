#include "common.h"
s32 _ZN5Sound15BGM__LoadByExdbEPKcbb(void *, const char *, u8, u8);
void *_Znwj(unsigned);
void func_0035FE34(void *);
void func_00361AD4(void *);
s32 func_0036900C(void *);
s32 func_0036903C(void *);
void func_00369310(void *, s32);
void *func_00627248(void *, const char *, u32);
s32 sceGsSyncV(s32);
u32 strlen(const char *);
extern void *D_00697F10;
extern void *D_006981D0;
/* matching device: weak binding prevents speculative loads in the branch delay slot. */
extern void *D_006B3EB0 __attribute__((weak));
extern u8 D_00744CD0[];

/* matching device: disable sibling calls and the first scheduling pass for the wait loop. */
void func_00362B2C(const char *name, u8 flag)
{
    s32 state;
again: ;
    s32 ready = func_0036900C(D_006981D0);
    /* matching device: reserve the sync argument in a0 before the branch. */
    register s32 zero asm("a0") = 0;

    if (!ready)
        goto wait;
    state = func_0036903C(D_006981D0);
    func_00627248(D_00744CD0, name, strlen(name));
    if (!D_006B3EB0) {
        void *sound = _Znwj(0x34);
        func_00361AD4(sound);
        D_006B3EB0 = sound;
    }
    if (!D_00697F10)
        func_0035FE34(D_006B3EB0);
    _ZN5Sound15BGM__LoadByExdbEPKcbb(D_006B3EB0, name, flag, state == 0);
    return;
wait:
    /* matching device: keep the sync argument live at the wait label. */
    __asm__("" : "+r"(zero));

    sceGsSyncV(zero);
    func_00369310(D_006981D0, 1);
    goto again;
}
