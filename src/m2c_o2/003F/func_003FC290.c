#include "common.h"

/* func_003FC290 (Sg2): with interrupts disabled, walk the sound handle classes and collect every handle whose
   entry matches (a, b, c), with the entry's word at +8; the loop after it is empty (its body was compiled out). */

s32 DIntr(void);
s32 EIntr(void);
s32 func_00403118(void *);
s32 sh_next_class(void);
s32 func_00403808(s32);
s32 sh_iterator(void);
s32 *func_00403410(s32);

extern s32 D_0072C4C0;

void func_003FC290(s32 a, s32 b, s32 c)
{
    s32 handles[52];
    s32 values[52];
    s32 n = 0;
    s32 intr;
    s32 i;

    intr = DIntr();
    func_00403118(&D_0072C4C0);
    while (func_00403808(sh_next_class()) != 0) {
        s32 h = sh_iterator();
        s32 *e = func_00403410(h);
        if (e[3] == a && e[5] == b && e[6] == c) {
            handles[n] = h;
            values[n] = e[2];
            n++;
        }
    }
    if (intr != 0) {
        EIntr();
    }
    for (i = 1; i < n; i++) {
    }
}
