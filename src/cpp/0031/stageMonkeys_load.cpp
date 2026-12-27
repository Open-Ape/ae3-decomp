#include "dropped_gadget.h"
#include "name_compare.h"

/* The two halves of a name occupy consecutive quadwords. */
struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
    bool operator!=(const Name &o) const { return !(*this == o); }
};

struct List;
extern "C" void StageMonkeyList_construct(List *self, s32 key) throw();

/* Field names in this file are inferred from their use here. */
struct List {
    s32 *entries;
    s32 count;
    List(s32 key) { StageMonkeyList_construct(this, key); }
};
struct Record {
    u8 pad[0x68];
    s32 key;
};

extern "C" {
extern s8 D_0072D520;
extern List *D_0072D528;
extern bool D_00696D04;
extern s32 D_00696D00; /* frames until droppedGadgets_countDown ends the wait */
extern const Name D_00708910;
extern const char D_00708930[];
Name *stage_getAreaName(void) throw();
Record *findArea(Name *name) throw();
void *getGameValues(void) throw();
s32 Variables_getNumber(void *table, const Name &name) throw();
Name Octaword_fromText(const char *text) throw();
s32 secondsToFrames(f32 seconds) throw();
}
void *operator new(unsigned size);

static inline void startWait(DroppedGadget &gadget)
{
    gadget.waits = true;
    gadget.known = false;
}

/* Reads the current stage's record, sets the flag at D_00696D04 and lets both gadgets wait for two seconds. */
extern "C" void stageMonkeys_load(void) {
    if (!D_0072D520) {
        D_0072D520 = 1;
        D_0072D528 = 0;
    }
    Record *record = findArea(stage_getAreaName());
    D_0072D528 = new List(record->key);

    D_00696D04 = Variables_getNumber(getGameValues(), Name(D_00708910)) != 0;
    D_00696D04 = D_00696D04 && *stage_getAreaName() != Octaword_fromText(D_00708930);

    startWait(D_00696CA0);
    startWait(D_00696CD0);
    D_00696D00 = secondsToFrames(2.0f);
}
