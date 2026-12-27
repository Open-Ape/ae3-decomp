#include "common.h"
#include "name_compare.h"

/* The two quadwords are compared as one key. */
typedef struct { u128 a, b; } Name;
void *createStageScene(Name *, s32);
void *getGameValues(void);
void mgsCodec_getNextArea(Name *);
void *MGSCodecScene_create(void);
void *MGSEndingScene_create(void);
void Variables_setText(void *, Name *, Name *);
extern const Name D_006F9370;
extern const Name D_006F9390;

/* Saves the next area as progress and returns its scene; after the last area this is the ending, after the prologue
 * another radio call. */
void *MGSCodecScene_createNextScene(void)
{
    Name name, key;
    void *owner;
    s32 empty, equal;

    mgsCodec_getNextArea(&name);
    empty = emptyName(name.a) && emptyName(name.b);
    if (empty & 0xFF)
        return MGSEndingScene_create();

    owner = getGameValues();
    key = D_006F9370;
    Variables_setText(owner, &key, &name);

    /* matching device: hold the upper quadword base in t7. */
    register const Name *q asm("t7") = &D_006F9390;
    u128 a = D_006F9390.a;
    /* matching device: finish the low load before using the upper base. */
    asm("" : "+r"(a) : "r"(q));
    u128 b;
    /* matching device: issue the upper load only after both inputs are ready. */
    asm("lq %0,%1" : "=r"(b) : "m"(q->b), "r"(a));
    key.a = a;
    key.b = b;
    equal = sameNameAsm2(name.a, key.a) && sameNameAsm2(name.b, key.b);
    if (equal & 0xFF)
        return MGSCodecScene_create();
    return createStageScene(&name, 0);
}
