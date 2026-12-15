#include "common.h"

typedef struct {
    s32 kind;
    s32 timer;
} Pending;

extern s8 D_0072D3F0;
extern Pending D_00772580;
extern s8 D_006496F0;
extern void func_0026EEF4(void);
extern void func_0026EFF4(void);

void func_0023874C(void)
{
    Pending *p;

    if (!D_0072D3F0) {
        D_00772580.timer = -1;
        D_0072D3F0 = 1;
    }
    p = &D_00772580;
    if (p->timer < 0)
        return;
    if (p->kind == 0) {
        func_0026EEF4();
    } else if (p->kind == 1) {
        func_0026EFF4();
    } else if (p->kind == 2) {
        func_0026EFF4();
        D_006496F0 = 0;
    }
    p->timer = -1;
}
