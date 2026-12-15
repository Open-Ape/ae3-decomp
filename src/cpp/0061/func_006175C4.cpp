#include "common.h"

extern "C" void *func_00271710(void);
extern "C" void *func_002716BC(void);

extern "C" void *func_006175C4(void *p)
{
    p = *(void **)p;
    if (p == 0) {
        return func_00271710();
    }
    return func_002716BC();
}
