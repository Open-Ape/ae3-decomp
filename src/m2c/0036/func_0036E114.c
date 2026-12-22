#include "common.h"

typedef struct E114Ent { s32 f0; void **f4; void *f8; s32 pad[9]; } E114Ent;
extern E114Ent D_00698238[];
extern s32 D_00744DB0;

void func_0036E114(void) {
    E114Ent *e = &D_00698238[D_00744DB0];
    if (e->f0 != 0) {
        void **p = e->f4;
        do {
            p = *p;
        } while (p == e->f8);
    }
    D_00744DB0 -= 1;
}
