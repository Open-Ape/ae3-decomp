// playerParry_setInterval: passes the table and a fixed name to Variables_setNumber with the 32-byte name kept in a function-local
// static (guard D_0072D540, copy of D_00713210). The element-wise copy constructor of Name gives retail's guard
// store ahead of the two sq (a plain struct copy puts the first sq before the sb).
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

extern const Name D_00713210;
extern "C" void *getStageValues(void);
extern "C" void Variables_setNumber(void *, const Name &, s32);

inline const Name &GetD_007728C0()
{
    static Name s = D_00713210;
    return s;
}

extern "C" void playerParry_setInterval(s32 value)
{
    void *table = getStageValues();
    Variables_setNumber(table, GetD_007728C0(), value);
    /* matching device: keep the last call from becoming a tail jump. */
    asm("");
}
