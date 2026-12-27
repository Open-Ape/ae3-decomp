#include "m2c_ee_packed.h"
#include "name_compare.h"

struct Name {
    s128 lo, hi;
    s32 empty() const { return emptyName(lo) && emptyName(hi); }
    bool any() const { return !empty(); }
};
struct Actor { u8 pad[0x50]; bool called; };

extern "C" {
extern const Name D_0071A6C0, D_0071A6E0; /* genie_jar_0, genie_jar_1 */
Actor *getGenie();
Actor *entities_find(const Name &);
void luaParam_setNamespaceFromEntity(void *);
void luaParam_getNameOrGivenName(Name *, const Name &, const Name &);

/* Marks the actor of getGenie and the actors named by the two jar settings as called. */
void personalPhone_keepGenieRunning(void *self)
{
    Name key, name, empty;
    Actor *actor = getGenie();
    if (actor)
        actor->called = true;
    luaParam_setNamespaceFromEntity(self);
    for (s32 i = 0; i < 2; i++) {
        if (i == 0)
            key = D_0071A6C0;
        else
            key = D_0071A6E0;
        empty.hi = empty.lo = 0;
        luaParam_getNameOrGivenName(&name, key, empty);
        empty.lo = 0;
        empty.hi = 0;
        if (name.any()) {
            actor = entities_find(name);
            if (actor)
                actor->called = true;
        }
    }
}
}
