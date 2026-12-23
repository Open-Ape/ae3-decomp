#include "common.h"

extern char D_006C32A0[];
void func_0048FF68(void *);
void func_0010EFE0(void *, char *);

void boss_FallObjct_doUpdate(u8 *p) {
    switch (*(int *)(p + 0x58)) {
    case 0: break;
    case 1:
        func_0010EFE0(*(void **)(p + 0xE0), D_006C32A0);
        (*(u8 **)(p + 0xE0))[0x11D] = 1;
        break;
    case 2:
        func_0048FF68(p);
        break;
    }
}
