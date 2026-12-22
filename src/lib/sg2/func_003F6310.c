#include "common.h"

typedef struct {
    void (*func)(void);
    s32 arg;
} Sg2Handler;

s32 D_0072C470;
s32 D_0072C604;
extern Sg2Handler D_00746E40[16];
s32 DIntr(void);
s32 func_0043FBF0(void);

void func_003F6310(void) {
    Sg2Handler *h = D_00746E40;
    s32 intr = DIntr();
    s32 i;

    if (D_0072C470 == 0) {
        D_0072C470 = 1;
        D_0072C604++;
        for (i = 0; i < 16; i++) {
            h->func();
            h->arg++;
            h++;
        }
        D_0072C470--;
    }
    if (intr) {
        func_0043FBF0();
    }
}
