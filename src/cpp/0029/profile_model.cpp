/* Build a character model from its profile record: place it, set its display flags and attach the parts that have
   a name. */
#include "common.h"
#include "name_compare.h"

typedef int Words __attribute__((vector_size(16)));

struct Name { Words lo, hi; };
struct Profile { u8 pad[0x200]; Name body, part[8]; };
struct Model {
    u8 pad[0x80];
    s128 position;
    u8 pad90[0x11];
    bool flagA1;
    u8 padA2[0xA];
    bool flagAC;
    u8 padAD[0xF];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
};

extern "C" {
extern const char D_006EF970[];
s32 ExdbMonkeyProfile_getTypeName();
/* matching device: the definition returns the object address as an integer. */
void *configPool_findTable(const char *, s32);
/* matching device: the definition takes the name by value, which the caller passes by address. */
Profile *ExdbMonkeyProfile_findRow(void *, const Name *);
Model *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
/* matching device: the definition takes the two names as plain words. */
void Puppet_construct(Model *, void *, s128, s128, const Name *, const Name *);
s32 Puppet_attachModel(Model *, const Name *);
}

static inline bool empty(const Words *lo, const Words *hi)
{
    return emptyName((u128)*lo) && emptyName((u128)*hi);
}

static inline bool emptyLast(const Words *lo, const Words *hi)
{
    return emptyName((u128)*lo) && emptyName((u128)*hi);
}

static inline void addPart(Model *model, const Name &key)
{
    if (!empty(&key.lo, &key.hi))
        Puppet_attachModel(model, &key);
}

extern "C" Model *filmLauncher_createMonkey(const Name *key, const s128 *a, const s128 *b, const s128 *position)
{
    Name name;
    void *db = configPool_findTable(D_006EF970, ExdbMonkeyProfile_getTypeName());
    name = *key;
    Profile *profile = ExdbMonkeyProfile_findRow(db, &name);
    Model *model = _Znwj(0x180);
    Octaword_fromText(&name, 0);
    Puppet_construct(model, 0, *a, *b, &profile->body, &name);
    model->position = *position;
    model->flagAC = true;
    model->flag11D = false;
    model->flagBC = false;
    model->flagA1 = false;

    addPart(model, profile->part[0]);
    addPart(model, profile->part[1]);
    addPart(model, profile->part[2]);
    addPart(model, profile->part[3]);
    addPart(model, profile->part[4]);
    addPart(model, profile->part[5]);
    addPart(model, profile->part[7]);
    const Name &last = profile->part[6];
    if (!emptyLast(&last.lo, &last.hi))
        Puppet_attachModel(model, &last);
    return model;
}
