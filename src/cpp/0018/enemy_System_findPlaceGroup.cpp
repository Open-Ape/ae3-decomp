#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

struct Obj_18A774 {
    Name *name;
};
struct Entry_18A774 {
    Obj_18A774 *obj;
    s32 value;
};
struct Table_18A774 {
    s32 p0;
    s32 count;
    Entry_18A774 *entries;
};

extern "C" Table_18A774 D_0063DD10;

/* Finds a group by its first place name and writes its size, returning null and setting the size to zero on failure. */
extern "C" Obj_18A774 *enemy_System_findPlaceGroup(const Name *key, s32 *out)
{
    s32 i;
    for (i = 0; i < D_0063DD10.count; i++) {
        Obj_18A774 *o = D_0063DD10.entries[i].obj;
        if (*o->name == *key) {
            *out = D_0063DD10.entries[i].value;
            return o;
        }
    }
    *out = 0;
    return 0;
}
