// player_isChildAlive: tests the table entry named by a function-local static (guard D_0072D538, copy of D_00713190)
// with Variables_getNumber and combines the result with the argument.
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

inline const Name &GetD_007728A0()
{
    static Name s = D_00713190;
    return s;
}

extern "C" bool player_isChildAlive(s32 on)
{
    void *table = getStageValues();
    return Variables_getNumber(table, GetD_007728A0()) & on;
}
