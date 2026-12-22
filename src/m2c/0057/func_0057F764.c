#include "common.h"

typedef struct Obj764 {
    void (**vt)(struct Obj764 *);
    u8 pad4[0x3A0 - 4];
    s32 f3A0;
    u8 pad3A4[0x421 - 0x3A4];
    _Bool f421; /* C++ bool: own alias set, unlike char */
} Obj764;

void func_0057F764(Obj764 *arg0) {
    arg0->f3A0 = 0;
    arg0->f421 = 0;
    arg0->vt[8](arg0);
}
