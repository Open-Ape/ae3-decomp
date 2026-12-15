#include "common.h"

typedef struct { u8 pad[8]; s32 h8; u8 padC[4]; s32 h10; s32 h14; u8 h18; u8 h19; } T;
void func_0018194C(T *, s32);
void func_00181A40(T *);

void func_00181B28(T *p) {
    switch (p->h8) {
    case 0:
        if (p->h14 < 0) {
            return;
        }
        if (p->h19 != 0) {
            return;
        }
        if (--p->h14 >= 0) {
            return;
        }
        if (p->h10 == 0) {
            return;
        }
        func_0018194C(p, 0);
        return;
    case 1:
        if (p->h14 < 0) {
            return;
        }
        if (--p->h14 >= 0) {
            return;
        }
        p->h14 = 0;
        if (p->h10 != 0) {
            func_0018194C(p, 0);
        } else {
            func_00181A40(p);
        }
        return;
    }
}
