#include "common.h"

struct Name {
    u128 first, second;
};
struct Key {
    u128 first, second;
    Key(const Name &n) : first(n.first), second(n.second) {}
};
extern "C" Name Octaword_fromText(const char *) throw();
extern "C" void FogSelectorEntity_create(Key);

extern "C" void script_new_ent_FogSelector(void *self, const char *s)
{
    FogSelectorEntity_create(Octaword_fromText(s));
}
