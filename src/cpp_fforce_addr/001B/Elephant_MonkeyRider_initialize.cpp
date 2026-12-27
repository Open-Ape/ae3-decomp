#include "common.h"
#include "name_compare.h"

struct Name {
    s128 lo, hi;
    bool empty() const { return emptyName(lo) && emptyName(hi); }
};

/* Layout and roles inferred from the profile lookup and model setup calls. */
struct Profile {
    u8 pad[0x200];
    Name model, parts[8];
};

struct ClipTable {
    u8 pad[0x38];
    void **entries;
    s32 count;

    void *get(s32 index) const { return index < count ? entries[index] : 0; }
};

struct Model_001B992C {
    u8 pad[0x20];
    void *resource;
    u8 pad24[0x5C];
    s128 position;
    u8 pad90[0x11];
    bool flagA1;
    u8 padA2[10];
    bool flagAC;
    u8 padAD[15];
    bool flagBC;
    u8 padBD[0x60];
    bool flag11D;
    u8 pad11E[0x62];
};

struct Actor_001B992C {
    void *vtable;
    s32 handle;
    Model_001B992C *model;
    ClipTable *clips;
    u8 pad10[0x10];
    Name key, name;
};

extern "C" {
extern const char D_006D5EE0[], D_006D5EF8[];
s32 snprintf(char *, u32, const char *, ...);
void Octaword_fromText(Name *, const char *);
ClipTable *enemy_System_acquireAnimSequences(const Name *, u8);
s32 ExdbMonkeyProfile_getTypeName();
s32 configPool_findTable(const char *, s32);
Profile *ExdbMonkeyProfile_findRow(s32, const Name *);
void Puppet_construct(Model_001B992C *, s32, s128, s128, const Name *, const Name *);
void Puppet_play(Model_001B992C *, void *, s32, s32);
void Puppet_setCulling(Model_001B992C *, s32);
void Puppet_setDetailRange(Model_001B992C *, s32, f32, f32);
s32 enemy_System_getAnimAttributeTable();
void Puppet_replay(Model_001B992C *, void *, s32, s32);
void elephant_attachModel(Model_001B992C *, const Name *);
}

static inline void addPart(Actor_001B992C *self, const Name &part)
{
    if (!part.empty())
        elephant_attachModel(self->model, &part);
}

/* Builds the rider model from its profile and starts its motions when a monkey boards or the enemy options specify a
 * rider. */
extern "C" void Elephant_MonkeyRider_initialize(Actor_001B992C *self, s32 handle, const Name &key,
                              const Name &name, const s128 &a, const s128 &b, const s128 &position)
{
    char buffer[32];
    Name temp;

    self->handle = handle;
    self->key = key;
    self->name = name;
    snprintf(buffer, sizeof(buffer), D_006D5EE0);
    Octaword_fromText(&temp, buffer);
    self->clips = enemy_System_acquireAnimSequences(&temp, 1);

    s32 table = configPool_findTable(D_006D5EF8, ExdbMonkeyProfile_getTypeName());
    temp = key;
    Profile *profile = ExdbMonkeyProfile_findRow(table, &temp);
    Model_001B992C *model = new Model_001B992C;
    Octaword_fromText(&temp, 0);
    Puppet_construct(model, handle, a, b, &profile->model, &temp);
    model->position = position;
    self->model = model;
    model->flag11D = false;

    Puppet_play(self->model, self->clips->get(0), 0, 1);
    self->model->flagBC = true;
    Puppet_setCulling(self->model, 1);
    Puppet_setDetailRange(self->model, 0, 0.0f, 1000.0f);
    self->model->resource = (void *)enemy_System_getAnimAttributeTable();
    self->model->flagA1 = false;
    self->model->flagAC = false;
    Puppet_replay(self->model, self->clips->get(2), 0, 1);

    addPart(self, profile->parts[0]);
    addPart(self, profile->parts[1]);
    addPart(self, profile->parts[2]);
    addPart(self, profile->parts[3]);
    addPart(self, profile->parts[4]);
    addPart(self, profile->parts[5]);
    addPart(self, profile->parts[7]);
    addPart(self, profile->parts[6]);
}
