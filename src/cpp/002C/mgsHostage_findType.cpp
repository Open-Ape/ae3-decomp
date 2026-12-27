#include "common.h"
#include "name_compare.h"

struct Name {
    u128 v[2];
    bool operator==(const Name &o) const { return sameName(v[0], o.v[0]) && sameName(v[1], o.v[1]); }
};

struct Entry {
    Name name;
    u8 pad[0x30];
};

extern "C" {
extern Entry D_00740AD0[9];

/* Finds the record of model and textures for a type of hostage; returns 0 if the type does not exist. */
Entry *mgsHostage_findType(const Name *n)
{
    Entry *e = D_00740AD0;
    for (s32 i = 0; i < 9; i++, e++) {
        if (e->name == *n) {
            return e;
        }
    }
    return 0;
}
}
