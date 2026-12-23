// ChipItemManagerEntity::ChipItemManagerEntity() (name from the game's own debug text at 0x006DE8D0). The object that
// looks after the chips that lie in a stage. In the game the class is in a nameless namespace, and there is one copy
// of the constructor, at 0x004D2C50. The names of the members are inferred.
#include "game/entity/ChipItemManagerEntity.h"

/* The virtual tables are in the game's data. */
#pragma interface

typedef simd::Octaword Name;

extern "C" {
extern bool D_006478CC;       /* is there a manager? */
extern const Name D_006DE910; /* "default" */
extern const char D_006DE8D0[]; /* the name of the constructor */
extern const char D_006DE930[]; /* "ChipItemManager" */
extern const char D_006DE940[]; /* "item" in Japanese */
extern const char D_006DE950[]; /* "item management" in Japanese */
void *func_0036EDAC(u32 size, const char *name, const char *function) throw();
Name Octaword_fromText(const char *) throw();
void *func_00281870() throw();
s32 func_0028197C(void *, const Name *) throw();
void func_002799B8(void *, s32) throw();
void func_00237D48(void *) throw();
void func_004D3180(void *) throw();
}

inline ChipItemPart::ChipItemPart() { func_00237D48(this); }
inline ChipItemMarkers::ChipItemMarkers() { func_004D3180(this); }

static inline void init(ChipItem &chip, s32 group)
{
    chip.active = false;
    chip.group = group;
    func_002799B8(chip.model, group);
}

extern "C" ChipItemManagerEntity *D_006478D0; /* the only manager */

ChipItemManagerEntity::ChipItemManagerEntity()
    : Entity(D_006DE930, sizeof(ChipItemManagerEntity), Octaword_fromText(D_006DE930), 8), f58(0), f5C(0),
      f60(0), f64(0), f68(0), f6C(0), usedCount(0)
{
    D_006478D0 = this;
    Name name;
    name = D_006DE910;
    group = func_0028197C(func_00281870(), &name);
    chips = (ChipItem *)func_0036EDAC(CHIPS * sizeof(ChipItem), D_006DE940, D_006DE8D0);
    used = (s16 *)func_0036EDAC(CHIPS * 2, D_006DE950, D_006DE8D0);
    for (s32 i = 0; i < CHIPS; i++)
        init(chips[i], group);
    D_006478CC = true;
}
