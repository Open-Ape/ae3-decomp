/* matching device: -fno-cse-follow-jumps for instruction scheduling and register allocation. */
#include "common.h"

typedef struct { u8 pad[8]; u16 *b; u16 *e; u16 *c; } G;
extern G *D_0063F8E0;
/* The C++ iterator is passed and returned as a single pointer. */
u16 *func_004C5DF4(u16 *, u16 *, u16 *, s32);
void func_004C5EC0(u16 **, u16 *, u16 *);

void func_001DFB80(s32 a) {
    u16 v = a;
    G *g = D_0063F8E0;
    u16 *r = func_004C5DF4(g->b, g->e, &v, 0);
    u16 *e;
    g = D_0063F8E0;
    G *current = g;
    e = current->e;
    if (r == e) {
        u16 **begin = &current->b;
        if (e != current->c) {
            if (e != NULL) {
                *e = v;
            }
            current->e = e + 1;
        } else {
            func_004C5EC0(begin, e, &v);
        }
    }
}
