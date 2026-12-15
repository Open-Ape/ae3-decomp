#include "common.h"

/* matching device: volatile handle field; retail re-reads it after the store */
typedef struct { s32 f0; volatile s32 f4; } D;
extern D D_00742308;
s32 sceDeci2Open(u16, void *, void (*)(void));
void func_003578CC(void);
void func_00359368(void *);

void func_00357B88(void *p) {
    D *d = &D_00742308;
    d->f4 = sceDeci2Open(0xE000, d, func_003578CC);
    if (d->f4 <= 0) {
        func_00359368(p);
    }
}
