#include "common.h"

void func_0035AB88(void *, const char *);
s32 func_0037DFD8(s32, const s128 *);

s32 func_0037E060(s32 obj, const char *str)
{
    s128 name[2];
    func_0035AB88(name, str);
    return func_0037DFD8(obj, name);
}
