#include "common.h"

struct M { u128 r[4]; };
struct S { u8 pad[0x10]; M m; bool b50; };

extern "C" void func_00105388(S *p, M m)
{
    p->b50 = true;
    p->m = m;
}
