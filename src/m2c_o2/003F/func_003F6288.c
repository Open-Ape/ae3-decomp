#include "common.h"

typedef void (*Callback)(void);
typedef struct { Callback callback; s32 value; } Entry;
extern Entry D_00746E40[];
void func_003F61B0(void);
s32 DIntr(void);
s32 func_0043FBF0(void);

s32 func_003F6288(Callback cb)
{
    s32 ret = -1;
    s32 state = DIntr();
    s32 i;

    for (i = 0; i < 16; i++) {
        Entry *entry = &D_00746E40[i];
        if (entry->callback == (Callback)cb) {
            entry->callback = func_003F61B0;
            entry->value = 0;
            ret = 0;
            break;
        }
    }
    if (state)
        func_0043FBF0();
    return ret;
}
