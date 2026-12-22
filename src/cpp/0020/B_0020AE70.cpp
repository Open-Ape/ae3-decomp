// B_0020AE70: base constructor. Stores the arguments and puts the object in the first free slot of the global table.
#include "common.h"

struct Name {
    u128 a, b;
};

struct B_0020AE70;

struct ObjectTable {
    s32 f0, f4;
    B_0020AE70 *slots[256];

    B_0020AE70 **begin() { return slots; }
    B_0020AE70 **end() { return slots + 256; }
};

extern "C" {
extern ObjectTable *D_00647A58;
/* matching device: std::find passes its iterator category as a fourth argument, which the matched definition leaves
   out because it does not use it. */
B_0020AE70 **func_004DD030(B_0020AE70 **first, B_0020AE70 **last, B_0020AE70 *const &value, s32 category);
}

inline B_0020AE70 **find(B_0020AE70 **first, B_0020AE70 **last, B_0020AE70 *const &value)
{
    return func_004DD030(first, last, value, 0);
}

struct B_0020AE70 {
    Name name;
    u8 pad30[0x10];
    const char *kind;
    s32 size;
    s32 level;
    s32 state;
    bool flag;
    s32 references;

    B_0020AE70(const char *kind, s32 size, const Name &name, s32 level);
    virtual void key();
    void addToTable() { *find(D_00647A58->begin(), D_00647A58->end(), (B_0020AE70 *)0) = this; }
};

B_0020AE70::B_0020AE70(const char *newKind, s32 newSize, const Name &newName, s32 newLevel)
    : name(newName), kind(newKind), size(newSize), level(newLevel), state(0), flag(false), references(0)
{
    addToTable();
}
