#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

/* Start values for the settings of the huge Specter: names of its models and motions empty. */
extern "C" void HugeSpecterEntitySettings_construct(Name *entries)
{
    entries[7] = Name();
    entries[6] = Name();
    entries[0] = Name();
    entries[3] = Name();
    entries[2] = Name();
    entries[5] = Name();
    entries[4] = Name();
    entries[1] = Name();
}
