#include "common.h"
#include "dropped_gadget.h"
typedef struct { s128 lo, hi; } Name;
extern const Name D_007089D0, D_007089F0;
void *_Znwj(u32);
void *getStageValues(void);
void MonkeyGadget_construct(void *, s32);
s32 Variables_getNumber(void *, const Name *);

void *MonkeyGadget_create(s32 id)
{
    Name key[2];
    void *table = getStageValues();
    void *p;
    key[0] = D_007089D0;
    if (Variables_getNumber(table, &key[0]) == id) {
        p = _Znwj(0x10);
        MonkeyGadget_construct(p, DROPPED_NET);
        return p;
    }
    key[1] = D_007089F0;
    if (Variables_getNumber(table, &key[1]) == id) {
        p = _Znwj(0x10);
        MonkeyGadget_construct(p, DROPPED_CLUB);
        return p;
    }
    return 0;
}
