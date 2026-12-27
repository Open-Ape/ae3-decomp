// playerParry_getInterval: passes the table and a fixed name to Variables_getNumber with the 32-byte name kept in a function-local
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
extern "C" s32 Variables_getNumber(void *, const Name &);

inline const Name &GetD_007728C0()
{
    static Name s = D_00713210;
    return s;
}

extern "C" s32 playerParry_getInterval(void)
{
    void *table = getStageValues();
    /* matching device: the local reference keeps the last call from becoming a tail jump. */
    const s32 &value = Variables_getNumber(table, GetD_007728C0());
    return value;
}
