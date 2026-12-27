#include "common.h"
#include "name_compare.h"
/* Looks up the current name and returns the data block of the matching entry, or the owner when none matches. */

struct Name {
    u128 v[2];
    Name() {}
    Name(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
    bool IsZero() const { return emptyName(v[0]) && emptyName(v[1]); }
    bool operator==(const Name &o) const { return sameName(v[0], o.v[0]) && sameName(v[1], o.v[1]); }
};

struct Entry {
    Name name;
    u8 data[0x20];
};

struct Owner {
    u8 pad0[0x24];
    s32 count;
    u8 pad28[0x18];
    Entry entries[1];
};

extern "C" {
s32 getAreaValues(void);
Name Variables_getText(s32, Name);
extern Name D_0071FD00;
}

/* Gives the name of the place where the vehicle appears: the partner of the player's start place, otherwise the
 * vehicle's own name. */
extern "C" void *VehicleEntitySettings_getSpawnName(Owner *self)
{
    Name found = Variables_getText(getAreaValues(), D_0071FD00);
    if (found.IsZero())
        return self;
    for (s32 i = 0; i < self->count; i++) {
        if (self->entries[i].name == found)
            return self->entries[i].data;
    }
    return self;
}
