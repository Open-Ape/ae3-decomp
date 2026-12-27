#include "common.h"

/* Sg2Sep_collectSame (Sg2): with interrupts disabled, walk the sound handle classes and collect every handle whose
   entry matches (a, b, c), with the entry's word at +8; the loop after it is empty (its body was compiled out). */

s32 DIntr(void);
s32 EIntr(void);
s32 sh_collectClass(void *);
s32 sh_next_class(void);
s32 sh_isValid(s32);
s32 sh_iterator(void);
s32 *sh_getPointer(s32);

extern s32 D_0072C4C0;

/* Lists the running sequences of the same sound effect with their serial numbers; the limit on them that probably
 * followed was compiled out. */
void Sg2Sep_collectSame(s32 a, s32 b, s32 c)
{
    s32 handles[52];
    s32 values[52];
    s32 n = 0;
    s32 intr;
    s32 i;

    intr = DIntr();
    sh_collectClass(&D_0072C4C0);
    while (sh_isValid(sh_next_class()) != 0) {
        s32 h = sh_iterator();
        s32 *e = sh_getPointer(h);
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
