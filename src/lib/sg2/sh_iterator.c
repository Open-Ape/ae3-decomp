#include "common.h"

typedef struct {
    u8 pad[0x2008];
    u32 count;
    s32 stack[0x200];
} ShStack;

s32 DIntr(void);
s32 func_0043FBF0(void);
void func_00403B00(const char *, s32, const char *, const char *);
extern ShStack D_0074FDC0;
extern char D_00727AC0[];
extern char D_00727AE0[];
extern char D_0072C5B0[];

s32 sh_iterator(void) {
    s32 old = DIntr();
    s32 ret;
    if (!(D_0074FDC0.count < 0x200)) {
        func_00403B00(D_00727AC0, 0x81, D_00727AE0, D_0072C5B0);
    }
    ret = D_0074FDC0.stack[D_0074FDC0.count];
    if (old) {
        func_0043FBF0();
    }
    return ret;
}
