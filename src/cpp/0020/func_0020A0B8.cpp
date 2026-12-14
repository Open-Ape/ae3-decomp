// func_0020A0B8: allocates a 0xA0-byte object and constructs it with func_00209AF0 and the 32-byte name kept in a
// function-local static (guard D_0072D3C0, copy of D_006DFD60).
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

extern const Name D_006DFD60;
extern "C" void func_00209AF0(void *, const Name &);

inline const Name &GetD_00772120()
{
    static Name s = D_006DFD60;
    return s;
}

extern "C" void *func_0020A0B8(void)
{
    void *p = operator new(0xA0);
    func_00209AF0(p, GetD_00772120());
    return p;
}
