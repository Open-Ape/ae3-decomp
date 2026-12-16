#include "common.h"

typedef struct { s32 h0; } S;
void func_0010AD6C(S *, s32);

void func_0010ACF0(S *p, f32 x) {
    s32 s = p->h0;
    if (s != 1) {
        if (s < 2) {
            if (s == 0 && x < 0.66f) {
                p->h0 = 1;
                func_0010AD6C(p, 1);
            }
        }
    } else if (x < 0.33f) {
        p->h0 = 2;
        func_0010AD6C(p, 1);
    }
}
