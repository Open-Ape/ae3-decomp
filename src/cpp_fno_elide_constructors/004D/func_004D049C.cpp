/* matching device: -fno-elide-constructors loads both name pairs before their stack stores. */
#include "common.h"

struct Name {
    u128 words[2];
};

extern "C" {
extern char D_006DC8F8[], D_006DC9E0[];
extern const Name D_006DC9A0, D_006DC9C0;
void func_0024B820(void *, u32);
void func_0024B828(void *);
s32 func_0025B980(void *);
void *func_0020C378(u128 *, u128 *);
void *func_00208BF4(s32);
void func_00288798();
void ***func_00281870();
void func_002819FC(void *);

void *func_004D049C(void **self)
{
    func_0024B820(D_006DC8F8, 0x80000080);
    if (!func_0025B980(self[2])) {
        Name a = D_006DC9A0, b = D_006DC9C0;
#ifdef VERSION_SCPS_15096
        return func_0020C378(b.words, a.words);
#else
        return func_00208BF4((s32)func_0020C378(a.words, b.words));
#endif
    }
    func_0024B828(D_006DC8F8);
    func_0024B820(D_006DC9E0, 0x80000080);
    func_00288798();
    func_0024B828(D_006DC9E0);
    func_002819FC(func_00281870());
    return 0;
}
}
