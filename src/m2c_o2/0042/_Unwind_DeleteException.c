#include "common.h"

typedef struct UnwExc {
    u64 exception_class;
    void (*cleanup)(s32, struct UnwExc *);
} UnwExc;

void _Unwind_DeleteException(UnwExc *exc)
{
    (*exc->cleanup)(1, exc);
}
