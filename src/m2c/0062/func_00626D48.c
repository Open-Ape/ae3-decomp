#include "common.h"

void func_00627FC0(void *);                   /* static */

typedef struct { s32 a; s32 b; s32 c; } S626D48;
void func_00626D48(S626D48 *arg0, void *allocator) {
    s32 old = arg0->c;
    arg0->c = old - 1;
    if (old <= 0) {
        func_00627FC0(arg0);
    }
}
