#include "common.h"

struct Name {
    s128 a, b;
};

extern "C" {
extern s32 stagePlaceholders;
extern const Name D_00718700;
void *PlaceholderTable_find(s32, const Name &);
}

/* Finds the place with the given name in the stage, or the one named _origin; used for the point where the monkey
 * appears. */
extern "C" void *generator_findPlace(const Name &name)
{
    void *r = PlaceholderTable_find(stagePlaceholders, name);
    if (r != 0)
        return r;
    Name def = D_00718700;
    return PlaceholderTable_find(stagePlaceholders, def);
}
