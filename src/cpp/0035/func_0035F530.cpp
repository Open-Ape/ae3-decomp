// func_0035F530: returns the option value named D_00713FF0 (a float read once through func_003713F8 and cached in
// D_00697F34, flag D_00697D70). The name is passed by value (copy constructor: the copy goes to the stack).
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

extern const Name D_00713FF0;
extern bool D_00697D70;
extern union Value { s32 i; f32 f; } D_00697F34;
extern "C" void *func_002716BC(void) throw();
extern "C" s32 func_003713F8(void *, Name) throw();

extern "C" f32 func_0035F530(void)
{
    if (!D_00697D70) {
        void *table = func_002716BC();
        s32 v = func_003713F8(table, D_00713FF0);
        D_00697D70 = 1;
        D_00697F34.i = v;
    }
    return D_00697F34.f;
}
