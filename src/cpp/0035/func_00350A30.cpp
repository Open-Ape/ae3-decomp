// func_00350A30: sets or clears the mask bits of the table value named by a function-local static (guard D_0072D538,
// copy of D_00713190): reads it with func_003713F8 and writes it back with func_00371424.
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
extern "C" void *func_00271710(void);
extern "C" s32 func_003713F8(void *, const Name &);
extern "C" void func_00371424(void *, const Name &, s32);

inline const Name &GetD_007728A0()
{
    static Name s = D_00713190;
    return s;
}

extern "C" void func_00350A30(s32 mask, u8 on)
{
    void *table = func_00271710();
    s32 value = func_003713F8(table, GetD_007728A0());
    if (on)
        value |= mask;
    else
        value &= ~mask;
    func_00371424(table, GetD_007728A0(), value);
    /* matching device: keep the last call from becoming a tail jump. */
    asm("");
}
