#include "common.h"

struct Vec;
struct BdIter { struct Vec *p; };

extern s32 func_0024D4F0(struct Vec *files, const char *key);

s32 func_0024DC84(struct BdIter *it, const char *key)
{
    return func_0024D4F0(it->p, key);
}
