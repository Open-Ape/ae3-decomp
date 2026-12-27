#include "common.h"

typedef struct {
    u8 pad[0x2008];
    s32 count;
    s32 stack[0x200];
} ShStack;

s32 DIntr(void);
s32 EIntr(void);
s32 Sg2Mem_checkInit(void);
void sg2_fatalError(const char *, s32, const char *, const char *);
extern ShStack D_0074FDC0;
extern char D_00727AC0[];
extern char D_00727AD0[];
extern char D_0072C5B0[];

s32 sh_next_class(void) {
    s32 old;
    s32 ret;
    Sg2Mem_checkInit();
    old = DIntr();
    if (D_0074FDC0.count >= 0x1FF) {
        sg2_fatalError(D_00727AC0, 0x71, D_00727AD0, D_0072C5B0);
    }
    D_0074FDC0.count++;
    ret = D_0074FDC0.stack[D_0074FDC0.count];
    if (old) {
        EIntr();
    }
    return ret;
}
