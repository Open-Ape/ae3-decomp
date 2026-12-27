/* matching device: register pin a1, empty asm barrier */
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef struct { s128 lo, hi; } Name;

typedef struct { char pad[0x14]; struct Owner *owner; } VBrokenState;
typedef struct Owner { char pad[0x440]; Name key; } Owner;
void BreakableEntity_createPieces(void *, void *);
void BreakableEntity_createFragments(void *, void *);

void VBrokenState_onFirstPreDraw(VBrokenState *self)
{
    Owner *owner = self->owner;
    register void *request asm("a1") = (char *)self + 0x48;
    __asm__("" : "+r"(request));
    int hit = 0;
    if (emptyName(owner->key.lo))
        hit = emptyName(owner->key.hi) != 0;
    int test = 1 ^ hit;

    if (test)
        BreakableEntity_createPieces(owner, request);
    else
        BreakableEntity_createFragments(owner, request);
}
