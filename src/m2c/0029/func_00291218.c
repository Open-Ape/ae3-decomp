#include "common.h"

typedef struct { u128 q[2]; } L;
typedef struct { u8 pad[0x80]; void *h80; } X;
extern X *D_00691FE0;
extern u8 D_00691FE4;
extern L D_0073FD10;
void func_0024025C(void *);
void func_0020AF68(X *);

void func_00291218(void) {
    X *p = D_00691FE0;
    if (p != NULL) {
        L l;
        func_0024025C(p->h80);
        p->h80 = NULL;
        func_0020AF68(p);
        D_00691FE0 = NULL;
        D_00691FE4 = 1;
        L *g = &D_0073FD10;
        g->q[0] = 0;
        g->q[1] = 0;
        l.q[0] = 0;
        l.q[1] = 0;
    }
}
