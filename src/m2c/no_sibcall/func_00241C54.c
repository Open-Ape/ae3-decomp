#include "common.h"

typedef struct { u8 b[0x80]; } E;
typedef struct { void *a; E *end; E *cap; } V;
extern V D_006490D8;
void func_004FE968(E *, void *);
void func_004FE1E8(V *, E *, void *);

void func_00241C54(void *x) {
    V *v = &D_006490D8;
    E *e = v->end;
    if (e != v->cap) {
        if (e != NULL) {
            func_004FE968(e, x);
        }
        v->end++;
    } else {
        func_004FE1E8(v, e, x);
    }
}
