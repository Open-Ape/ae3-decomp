#include "common.h"

extern const char *D_006496D8;
extern const char D_006EC9F0[], D_006EC9F8[], D_006ECA00[], D_006EC550[];
s32 strncmp(const char *, const char *, u32);

f32 func_00266EC4(void)
{
    const char *name = D_006496D8;
    f32 result;
    s32 different;
    different = strncmp(name, D_006EC9F0, 4);
    result = -13.0f;
    if (!different)
        return result;
    different = strncmp(name, D_006EC9F8, 4);
    result = -26.0f;
    if (!different)
        return result;
    different = strncmp(name, D_006ECA00, 4);
    result = -0.2f;
    if (!different)
        return result;
    different = strncmp(name, D_006EC550, 4);
    result = -0.1f;
    if (!different)
        return result;
    return 0.0f;
}
