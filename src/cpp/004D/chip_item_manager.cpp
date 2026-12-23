// ChipItemManagerEntity::ChipItemManagerEntity() (name from the game's own debug text at 0x006DE8D0). The object that
// looks after the chips that lie in a stage. In the game the class is in a nameless namespace, and there is one copy
// of the constructor, at 0x004D2C50. The names of the members are inferred.
#include "common.h"

/* The virtual tables are in the game's data. */
#pragma interface

struct Name {
    u128 lo, hi;
};

extern "C" {
extern bool D_006478CC;       /* is there a manager? */
extern const Name D_006DE910; /* "default" */
extern const char D_006DE8D0[]; /* the name of the constructor */
extern const char D_006DE930[]; /* "ChipItemManager" */
extern const char D_006DE940[]; /* "item" in Japanese */
extern const char D_006DE950[]; /* "item management" in Japanese */
void *func_0036EDAC(u32 size, const char *name, const char *function) throw();
Name func_0035AB88(const char *) throw();
void *func_00281870() throw();
s32 func_0028197C(void *, const Name *) throw();
void func_002799B8(void *, s32) throw();
void func_00237D48(void *) throw();
void func_004D3180(void *) throw();
}

/* Base class of the objects in a stage (placeholder name: the address of its constructor). */
struct B_0020AE70 {
    Name name;
    u8 pad30[0x10];
    const char *kind;
    s32 size;
    s32 level;
    s32 state;
    bool flag;
    s32 references;

    B_0020AE70(const char *kind, s32 size, const Name &name, s32 level) throw();
    virtual void key();
};

struct Part80 {
    u128 a, b;
    s32 c;
    Part80() { func_00237D48(this); }
};

/* The counter on the screen. */
struct Panel {
    u8 data[0x4D0];
    Panel() { func_004D3180(this); }
};

struct Chip {
    u8 pad00[0x20];
    bool active;
    s32 group;
    u8 pad28[0x14];
    u8 model[0x144];

    void init(s32 newGroup)
    {
        active = false;
        group = newGroup;
        func_002799B8(model, newGroup);
    }
};

struct ChipItemManagerEntity : B_0020AE70 {
    enum { CHIPS = 64 };

    s32 unknown58, unknown5C, unknown60, unknown64, unknown68, unknown6C;
    s32 group;
    Chip *chips;
    void *chipState;
    s32 unknown7C;
    Part80 part80;
    Panel panel;

    ChipItemManagerEntity();
    virtual void key();
};

extern "C" ChipItemManagerEntity *D_006478D0; /* the only manager */

ChipItemManagerEntity::ChipItemManagerEntity()
    : B_0020AE70(D_006DE930, sizeof(ChipItemManagerEntity), func_0035AB88(D_006DE930), 8), unknown58(0), unknown5C(0),
      unknown60(0), unknown64(0), unknown68(0), unknown6C(0), unknown7C(0)
{
    D_006478D0 = this;
    Name name;
    name = D_006DE910;
    group = func_0028197C(func_00281870(), &name);
    chips = (Chip *)func_0036EDAC(CHIPS * sizeof(Chip), D_006DE940, D_006DE8D0);
    chipState = func_0036EDAC(CHIPS * 2, D_006DE950, D_006DE8D0);
    for (s32 i = 0; i < CHIPS; i++)
        chips[i].init(group);
    D_006478CC = true;
}
