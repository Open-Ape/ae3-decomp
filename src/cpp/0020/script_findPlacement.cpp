#include "common.h"

struct Name {
    u128 first, second;
};

extern "C" s32 PlaceholderTable_find(void *, const Name &);
extern void *stagePlaceholders;
extern Name D_006E0A30;

extern "C" s32 script_findPlacement(const Name &n)
{
    s32 r = PlaceholderTable_find(stagePlaceholders, n);
    if (r != 0) {
        return r;
    }
    return PlaceholderTable_find(stagePlaceholders, Name(D_006E0A30));
}
