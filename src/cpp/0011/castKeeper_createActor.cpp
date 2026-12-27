#include "common.h"

/* A 32-byte name. The copy reads plain quadwords. */
union Block {
    u128 q;
    char text[16];
};

struct Name {
    u128 lo, hi;
    Name() {}
    Name(const Name &o)
    {
        /* matching device: writing through a union makes the later handle accesses wait for the name copy. */
        ((Block *)&lo)->q = o.lo;
        ((Block *)&hi)->q = o.hi;
    }
};

struct Model;

/* One 16-byte record per model. Only the owner of the first record is used. */
struct Entry {
    void *owner;
    s32 state;
    void *data;
    Model *model;
};

extern "C" {
extern const char D_006C5070[];
extern const Name D_006C5010, D_006C5030, D_006C5050;
Name Octaword_fromText(const char *);
/* matching device: the name is passed by value; the definition takes its address. */
Model *MonkeyPacks_createPuppet(void *, void *, Name);
/* matching device: the name is passed by value and the flag as s32; the definition uses a reference and u8. */
s32 Puppet_setMotion(Model *, Name, s32, s32, f32);
void Puppet_applyMotions(Model *);
/* matching device: the float result is ignored. */
f32 Puppet_getMotionLength(Model *, s32, s32);
void Puppet_createSimulations(Model *);
/* matching device: both names are passed by value; the definition declares only the first argument. */
s32 Puppet_replaceTexture(Model *, Name, Name);
void Puppet_preDraw(Model *);
void Puppet_update(Model *);
void Puppet_updateSimulations(Model *);
void Puppet_show(Model *, s32);
}

/* When the entry is loaded, creates its model, starts the first motion and runs it for 60 steps. */
extern "C" void castKeeper_createActor(Entry *entries, s32 index)
{
    if (entries[index].state != 2)
        return;
    /* matching device: a named zero is loaded straight into the argument register. */
    f32 start = 0.0f;
    Model *model = MonkeyPacks_createPuppet(entries->owner, entries[index].data, Octaword_fromText(D_006C5070));
    entries[index].state = 3;
    entries[index].model = model;
    if (Puppet_setMotion(model, D_006C5010, 0, 0, start))
        Puppet_applyMotions(model);
    Puppet_getMotionLength(model, 0, 0);
    Puppet_createSimulations(entries[index].model);
    Puppet_replaceTexture(entries[index].model, D_006C5050, D_006C5030);
    Puppet_preDraw(entries[index].model);
    Puppet_update(entries[index].model);
    for (s32 i = 0; i < 60; i++)
        Puppet_updateSimulations(entries[index].model);
    if (index >= 5)
        Puppet_show(entries[index].model, 0);
}
