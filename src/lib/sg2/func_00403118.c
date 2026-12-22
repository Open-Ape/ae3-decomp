#include "common.h"

/* Sg2 handle table: handles at +8, 8-byte names at +0x1008, iterator index at +0x2008, result list at +0x200C
 * (read back by sh_iterator). Collects every live handle whose name matches into the list, ends it with
 * func_00403408()'s marker, resets the iterator and returns the number found.
 * The result goes through a separate variable and the counter is cleared afterwards: that extra reference makes
 * GCC split the counter's live range after the loop (retail's "move s2,s5") and gives retail's s0/s1 order. */
typedef struct {
    s32 pad0[2];
    s32 handle[0x200];
    s32 pad808[0x200];
    char name[0x200][8];
    s32 cur;
    s32 found[0x201];
} SgTable;

extern SgTable D_0074FDC0;

void func_004030E8(void);
s32 DIntr(void);
s32 func_0043FBF0(void);
s32 func_00403808(s32);
s32 func_00403408(void);
int strcmp(const char *, const char *);

s32 func_00403118(const char *name) {
    s32 i;
    s32 intr;
    s32 count;
    s32 ret;

    count = 0;
    func_004030E8();
    intr = DIntr();
    for (i = 0; i < 0x200; i++) {
        if (func_00403808(D_0074FDC0.handle[i]) && strcmp(name, D_0074FDC0.name[i]) == 0) {
            D_0074FDC0.found[count++] = D_0074FDC0.handle[i];
        }
    }
    D_0074FDC0.found[count] = func_00403408();
    ret = count;
    count = 0;
    D_0074FDC0.cur = -1;
    if (intr) {
        func_0043FBF0();
    }
    return ret;
}
