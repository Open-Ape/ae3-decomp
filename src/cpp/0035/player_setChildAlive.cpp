// player_setChildAlive: sets or clears the mask bits of the table value named by a function-local static (guard D_0072D538,
// copy of D_00713190): reads it with Variables_getNumber and writes it back with Variables_setNumber.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si v[2];
    Name(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
};

extern const Name D_00713190;
extern "C" void *getStageValues(void);
extern "C" s32 Variables_getNumber(void *, const Name &);
extern "C" void Variables_setNumber(void *, const Name &, s32);

inline const Name &GetD_007728A0()
{
    static Name s = D_00713190;
    return s;
}

extern "C" void player_setChildAlive(s32 mask, u8 on)
{
    void *table = getStageValues();
    s32 value = Variables_getNumber(table, GetD_007728A0());
    if (on)
        value |= mask;
    else
        value &= ~mask;
    Variables_setNumber(table, GetD_007728A0(), value);
    /* matching device: keep the last call from becoming a tail jump. */
    asm("");
}
