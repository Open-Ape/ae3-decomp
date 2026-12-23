#include "common.h"

typedef void (*func_ptr)(void);

extern func_ptr D_0062E8A0[];

void __do_global_ctors_aux(void) {
    func_ptr *p;

    for (p = D_0062E8A0 - 1; *p != (func_ptr)-1; p--) {
        (*p)();
    }
}
