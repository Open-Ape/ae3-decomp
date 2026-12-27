#include "common.h"

typedef struct {
    void *vtable;
} Functor;

extern s8 D_0072D450;
extern u8 D_0072D458[];
extern u8 MonkeyMapDestroyer_vtable[];
extern void monkeyMap_destroyMap(void);
extern s32 NameMap_construct(void *obj);
extern s32 atexit(void (*fn)(void));
extern s32 NameMap_forEachWithDestroyer(void *obj, Functor *f);
extern s32 MonkeyMapDestroyer_destruct(Functor *f);
extern s32 NameMap_clear(void *obj);

/* Frees the lists of monkeys of all stages. */
void monkeyMap_unload(void)
{
    Functor f;

    if (D_0072D450 == 0) {
        NameMap_construct(D_0072D458);
        D_0072D450 = 1;
        atexit(monkeyMap_destroyMap);
    }
    f.vtable = MonkeyMapDestroyer_vtable;
    NameMap_forEachWithDestroyer(D_0072D458, &f);
    MonkeyMapDestroyer_destruct(&f);
    NameMap_clear(D_0072D458);
}
