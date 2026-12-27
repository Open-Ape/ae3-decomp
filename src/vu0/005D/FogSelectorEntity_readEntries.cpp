#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

struct Name {
    s128 lo, hi;
    Name() { hi = 0; lo = 0; }
};
static inline bool operator==(const Name &a, const Name &b) { return sameName(a.lo, b.lo) && sameName(a.hi, b.hi); }
struct Entry {
    Name name;
    u8 data[0x40];
};
extern "C" void FogParam_construct(void *);
struct RegistryTable { void *pad[2]; void *(*find)(Entity *, s128); };
struct Self { u8 pad[0x5C]; s32 entries[3]; };
extern "C" {
extern Name D_00718360, D_00718380, D_007183A0;
extern s128 D_00718340; /* "iFogParamHolder" */
extern const char D_007183C0[], D_007183D0[];
void luaParam_setNamespaceFromEntity(Self *);
s32 sprintf(char *, const char *, ...);
Name luaParam_getNameOrGivenName(const char *, const Name &);
Entity *getTrapSingle();
void FogParamHolder_find(void *, const Name &, void *);
void vector_pushBack_FogSelectorEntry(void *, Entry **);

/* Makes the list of triggers and the fog that belongs to each from the script settings of the object, at most 32;
 * called in the first update. */
void FogSelectorEntity_readEntries(Self *self)
{
    luaParam_setNamespaceFromEntity(self);
    for (s32 i = 0; i < 32; i++) {
        char text[0x40];
        sprintf(text, D_007183C0, i);
        Name name = luaParam_getNameOrGivenName(text, Name(D_00718360));
        if (!(name == Name(D_00718380))) {
            Entry *entry = (Entry *)::operator new(sizeof(Entry));
            FogParam_construct(entry->data);
            entry->name = Name();
            Entry *item = entry;
            entry->name = name;
            char key[0x40];
            sprintf(key, D_007183D0, i);
            const Name &value = luaParam_getNameOrGivenName(key, Name(D_007183A0));
            Entity *registry = getTrapSingle();
            FogParamHolder_find(registry->query(D_00718340), value, item->data);
            vector_pushBack_FogSelectorEntry(self->entries, &item);
        }
    }
}
}
