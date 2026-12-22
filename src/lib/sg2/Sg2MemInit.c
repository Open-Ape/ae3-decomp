#include "common.h"

s32 DIntr(void);
s32 func_0043FBF0(void);
void *Sg2MemAlloc(s32 size, void *name);
s32 func_00403BA8(void *a, s32 b, void *c, void *d, void *e);
s32 work_clear(s32 i);

s32 D_0072C5A8;
extern char D_00727BB0[];
extern char D_00727AC0[];
extern char D_00727BC0[];
extern char D_00727BD0[];
typedef struct { s32 a; s32 b; } S74FDC0;
extern S74FDC0 D_0074FDC0;

void Sg2MemInit(void) {
    s32 i;
    s32 intr;

    D_0072C5A8 = 1;
    intr = DIntr();
    func_00403BA8(D_00727AC0, 0x1B4, D_00727BC0, D_00727BD0, Sg2MemAlloc(0x400, D_00727BB0));
    D_0074FDC0.a = 1;
    D_0074FDC0.b = 0;
    for (i = 0; i < 0x200; i++) {
        work_clear(i);
    }
    if (intr) {
        func_0043FBF0();
    }
}
