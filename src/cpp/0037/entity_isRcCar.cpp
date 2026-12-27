#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { a = *(const u128 *)((const char *)&o); b = *(const u128 *)((const char *)&o + 16); }
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

struct Obj {
    u8 pad[0x10];
    Name name;
    bool IsNamed(const Name &n) const { return sameName(name.a, n.a) && sameName(name.b, n.b); }
};

extern "C" {
extern const char D_00719240[];
Name Octaword_fromText(const char *) throw();
}

/* Whether the object is the RC car, by its name; false if there is none. */
extern "C" bool entity_isRcCar(Obj *o)
{
    if (o == 0)
        return false;
    {
        Name n = Octaword_fromText(D_00719240);
        return o->IsNamed(n);
    }
}
