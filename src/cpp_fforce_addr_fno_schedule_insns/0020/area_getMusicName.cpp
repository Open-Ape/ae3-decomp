/* matching device: -fforce-addr -fno-schedule-insns preserves the instruction order and register allocation. */
#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    Name() { a = 0; b = 0; }
    Name(const Name &o) : a(o.a), b(o.b) {}
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

struct Rec202 {
    u8 pad[0x20];
    Name name;
};

extern "C" {
extern Name D_006DDFF0;
void *findArea(s32 id);
}

/* Name of record id, or the empty name when the record carries the null name. */
extern "C" Name area_getMusicName(s32 id)
{
    Rec202 *r = (Rec202 *)findArea(id);
    Name null(D_006DDFF0);
    if (r->name == null) {
        return Name();
    }
    return r->name;
}
