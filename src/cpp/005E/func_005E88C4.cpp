#include "common.h"

/* Each name copy uses two consecutive quadwords. */
struct Name { s128 low, high; };

extern "C" {
extern s32 D_006496F8;
extern s32 D_006B5818, D_006B581C, D_006B5820;
extern s8 D_0072D550;
extern void *D_0072D558;
extern const Name D_00719590, D_007195B0;
void func_003FF9B8();
s32 func_0037052C(void *);
void *func_003704E8(void *);
void func_0035C4D0(void *, s32);
void *func_00362178(const Name &);

/* The two counters follow bits 9 and 10. The first frame selects a name by state. */
/* The caller passes its state through a0. This routine only accesses globals. */
void func_005E88C4(void *)
{
    /* matching device: keep the input address across the first counter update. */
    const s32 *keys = &D_006496F8;
    if (D_006496F8 & 0x200)
        ++D_006B5818;
    else
        D_006B5818 = 0;
    if (*keys & 0x400)
        ++D_006B581C;
    else
        D_006B581C = 0;
    if (D_006B581C > 0)
        func_003FF9B8();
    if (!D_0072D550) {
        D_0072D550 = 1;
        D_0072D558 = 0;
    }

    Name name;
    switch (D_006B5820) {
    case 0:
        if (D_006B5818 == 1) {
            name = D_00719590;
            D_0072D558 = func_00362178(name);
            D_006B5820 = 1;
        }
        break;
    case 1:
        if (D_006B5818 == 1 && (u8)func_0037052C(D_0072D558)) {
            func_0035C4D0(func_003704E8(D_0072D558), 1);
            name = D_007195B0;
            D_0072D558 = func_00362178(name);
        }
        break;
    }
}
}
