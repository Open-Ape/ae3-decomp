#include "common.h"

extern s32 func_0038E408(void **, const char *);

s32 func_0038E4BC(void **model, const char *name)
{
    s32 i = func_0038E408(model, name);
    return i < 0 ? 0 : i;
}
