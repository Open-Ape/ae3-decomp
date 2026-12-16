#include "common.h"
#include "m2c_macros.h"

s32 DIntr(void);
s32 func_003FC6F8(s32);
s32 func_00402AB0(s32);
s32 func_00403118(const char *);
s32 func_00403410(s32);
s32 func_00403808(s32);
s32 func_0043FBF0(void);
s32 sh_iterator(void);
s32 sh_next_class(void);
extern const char D_0072C4C0[];

s32 func_003FC900(s32 id)
{
    s32 restore;
    s32 current;

    if (func_00402AB0(id)) {
        restore = DIntr();
        func_00403118(D_0072C4C0);
next:
        if (func_00403808(sh_next_class()))
            goto visit;
        if (restore)
            func_0043FBF0();
    }
    return 0;

visit:
    current = sh_iterator();
    if (M2C_FIELD(func_00403410(current), s32 *, 0xC) == id)
        func_003FC6F8(current);
    goto next;
}
