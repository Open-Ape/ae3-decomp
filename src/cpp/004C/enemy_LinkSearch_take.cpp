#include "common.h"
#include "name_compare.h"
struct Name_004C3448 {
    u128 a, b;
    bool operator==(const Name_004C3448 &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};
struct Obj_004C3448 {
    s32 pad0;
    Name_004C3448 *name;
    bool found;
};
extern "C" Name_004C3448 *Placeholder_getLink(s32);
/* Records whether an enemy place links to the destination being checked by the link counter. */
extern "C" void enemy_LinkSearch_take(Obj_004C3448 *self, s32 id)
{
    Name_004C3448 *n = self->name;
    if (*n == *Placeholder_getLink(id)) {
        self->found = true;
    }
}
