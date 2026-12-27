#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Object {
    u8 raw[0x120];
};

extern "C" {
extern const char D_006FA2F0[]; /* "mgs_hstg_flag" */
void *getGameValues();
Name Octaword_fromText(const char *);
u32 Variables_getNumber(void *, const Name &);
void *_Znwj(__SIZE_TYPE__);
void MGSHostageEntity_construct(void *, const Name &, s32, s128, s128, s128, s128, s128, const Name &, const Name &, const Name &);
}

/* Creates the object unless its bit in the saved flags is already set. */
extern "C" Object *MGSHostageEntity_create(const Name &model, s32 index, s128 position, s128 a, s128 b, s128 c, s128 d,
                                 const Name &first, const Name &second, const Name &third)
{
    /* matching device: the flag store and the new object share one variable, which keeps both in s0. */
    void *object = getGameValues();
    u32 found = (Variables_getNumber(object, Octaword_fromText(D_006FA2F0)) >> index) & 1;
    object = 0;
    if (!found) {
        object = _Znwj(sizeof(Object));
        MGSHostageEntity_construct(object, model, index, position, a, b, c, d, first, second, third);
    }
    return (Object *)object;
}
