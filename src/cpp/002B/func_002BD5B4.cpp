#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name { v4si a, b; Name() {} Name(const Name &o) : a(o.a), b(o.b) {} };

extern "C" {
extern Name D_006F9150;
void *func_002716BC(void) throw();
Name func_003714A0(void *x, Name n) throw();
}

extern "C" Name func_002BD5B4(void)
{
    return func_003714A0(func_002716BC(), D_006F9150);
}
