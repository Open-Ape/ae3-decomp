#include "common.h"

typedef struct { u8 b[0x1C]; } X;
void func_001F7964(X *);

void func_001F6DA8(X *p) {
    X *e;
    if (p + 1 != NULL) {
        e = p + 3;
    loop:
        if (p + 1 != e) {
            e--;
            func_001F7964(e);
            goto loop;
        }
    }
    func_001F7964(p);
}
