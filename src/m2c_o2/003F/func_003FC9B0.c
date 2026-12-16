#include "common.h"

extern const char D_0072C4C0[];
s32 DIntr(void);
s32 func_0043FBF0(void);
s32 func_00403118(const char *);
s32 sh_next_class(void);
s32 func_00403808(s32);
s32 sh_iterator(void);
s32 func_003FC6F8(s32);

s32 func_003FC9B0(void)
{
    s32 state = DIntr();
    func_00403118(D_0072C4C0);
    while (func_00403808(sh_next_class()))
        func_003FC6F8(sh_iterator());
    if (state)
        func_0043FBF0();
    return 0;
}
