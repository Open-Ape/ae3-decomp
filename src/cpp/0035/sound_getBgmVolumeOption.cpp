// sound_getBgmVolumeOption: returns the option value named D_00713FF0 (a float read once through Variables_getNumber and cached in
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
extern "C" void *getGameValues(void) throw();
extern "C" s32 Variables_getNumber(void *, Name) throw();

extern "C" f32 sound_getBgmVolumeOption(void)
{
    if (!D_00697D70) {
        void *table = getGameValues();
        s32 v = Variables_getNumber(table, D_00713FF0);
        D_00697D70 = 1;
        D_00697F34.i = v;
    }
    return D_00697F34.f;
}
