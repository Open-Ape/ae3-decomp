#include "common.h"

typedef struct { s32 h; } E;
void func_0015DC24(E *);
void _ZdlPv(void *);

void func_0010DF0C(E **pp) {
    E *a = *pp;
    if (a != NULL) {
        E *e = a + 8;
    loop:
        if (a != e) {
            e--;
            func_0015DC24(e);
            goto loop;
        }
        _ZdlPv(a);
    }
    *pp = NULL;
}
