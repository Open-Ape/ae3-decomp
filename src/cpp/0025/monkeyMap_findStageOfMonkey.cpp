#include "common.h"

struct Visitor_0025CAC8 {
    void *vt;
    void *key;
    s32 result;
};

extern "C" {
extern s8 D_0072D450;
extern u8 D_0072D458[];
extern u8 MonkeyStageFinder_vtable[];
void NameMap_construct(void *);
void monkeyMap_destroyMap();
int atexit(void (*)());
void NameMap_forEach(void *, Visitor_0025CAC8 *);
void MonkeyStageFinder_destruct(Visitor_0025CAC8 *);
s32 monkeyMap_findStageOfMonkey(void *key);
}

/* Finds the name of the stage in which the monkey with this number lives, or 0; the fortune telling shows it. */
s32 monkeyMap_findStageOfMonkey(void *key)
{
    if (!D_0072D450) {
        NameMap_construct(D_0072D458);
        D_0072D450 = 1;
        atexit(monkeyMap_destroyMap);
    }
    Visitor_0025CAC8 v;
    v.vt = MonkeyStageFinder_vtable;
    v.key = key;
    v.result = 0;
    NameMap_forEach(D_0072D458, &v);
    s32 r = v.result;
    MonkeyStageFinder_destruct(&v);
    return r;
}
