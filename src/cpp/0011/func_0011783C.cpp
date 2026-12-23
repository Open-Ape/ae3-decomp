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
Model *func_0025DEA4(void *, void *, Name);
/* matching device: the name is passed by value and the flag as s32; the definition uses a reference and u8. */
s32 func_00276B68(Model *, Name, s32, s32, f32);
void func_002767F4(Model *);
/* matching device: the float result is ignored. */
f32 func_002773D4(Model *, s32, s32);
void func_002773BC(Model *);
/* matching device: both names are passed by value; the definition declares only the first argument. */
s32 func_00277138(Model *, Name, Name);
void func_00278014(Model *);
void func_002782E0(Model *);
void func_00278550(Model *);
void func_0027651C(Model *, s32);
}

/* When the entry is loaded, creates its model, starts the first motion and runs it for 60 steps. */
extern "C" void func_0011783C(Entry *entries, s32 index)
{
    if (entries[index].state != 2)
        return;
    /* matching device: a named zero is loaded straight into the argument register. */
    f32 start = 0.0f;
    Model *model = func_0025DEA4(entries->owner, entries[index].data, Octaword_fromText(D_006C5070));
    entries[index].state = 3;
    entries[index].model = model;
    if (func_00276B68(model, D_006C5010, 0, 0, start))
        func_002767F4(model);
    func_002773D4(model, 0, 0);
    func_002773BC(entries[index].model);
    func_00277138(entries[index].model, D_006C5050, D_006C5030);
    func_00278014(entries[index].model);
    func_002782E0(entries[index].model);
    for (s32 i = 0; i < 60; i++)
        func_00278550(entries[index].model);
    if (index >= 5)
        func_0027651C(entries[index].model, 0);
}
