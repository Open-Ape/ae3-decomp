#include "common.h"
#include "dropped_gadget.h"
typedef struct { s128 lo, hi; } Name;
extern const Name D_007089D0, D_007089F0;
void *_Znwj(u32);
void *func_00271710(void);
void func_00315464(void *, s32);
s32 func_003713F8(void *, const Name *);

void *func_00317408(s32 id)
{
    Name key[2];
    void *table = func_00271710();
    void *p;
    key[0] = D_007089D0;
    if (func_003713F8(table, &key[0]) == id) {
        p = _Znwj(0x10);
        func_00315464(p, DROPPED_NET);
        return p;
    }
    key[1] = D_007089F0;
    if (func_003713F8(table, &key[1]) == id) {
        p = _Znwj(0x10);
        func_00315464(p, DROPPED_CLUB);
        return p;
    }
    return 0;
}
