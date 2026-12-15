#include "common.h"

typedef struct { void *a; void *b; s32 c; } O;
extern s8 D_0072DCF8;
extern O D_0072DD00;
extern u8 D_006A3B68[];
extern u8 D_006BA480[];
void *func_003216BC(void);
void func_0020B76C(void *, O *);

void func_0010FE38(void) {
    if (D_0072DCF8 == 0) {
        D_0072DD00.b = D_006BA480;
        D_0072DD00.c = 150;
        D_0072DD00.a = D_006A3B68;
        D_0072DCF8 = 1;
    }
    func_0020B76C(func_003216BC(), &D_0072DD00);
}
