#include "common.h"

struct Name;
extern "C" void Octaword_fromText(Name *, const char *) throw();

struct Name {
    u128 first, second;
    Name() {}
    Name(const char *s) : first(0), second(0) { Octaword_fromText(this, s); }
};
struct Key {
    Name n;
    Key(const char *s)
    {
        Name source;
        source.first = 0;
        source.second = 0;
        n.first = 0;
        n.second = 0;
        Octaword_fromText(&source, s);
        n = source;
    }
};
extern "C" void *Liq_create(Key);

extern "C" void script_new_ent_Liq(void *self, const char *s)
{
    Liq_create(Key(s));
}
