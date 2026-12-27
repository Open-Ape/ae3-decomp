#include "game/entity/MGSGeneratorEntity.h"

struct Name { u128 a, b; Name() {} };
extern "C" {
extern u8 MGSGeneratorEntity_vtable[];
extern char D_006F95C0[];
void Entity_construct_base(MGSGeneratorEntity *, const char *, s32, const Name *, s32);
void MGSGeneratorAreas_construct(void *);

void MGSGeneratorEntity_construct(MGSGeneratorEntity *p, const Name *key, const Name *names, s32 count)
{
    Entity_construct_base(p, D_006F95C0, sizeof(MGSGeneratorEntity), key, 5);
    *(u8 **)p = MGSGeneratorEntity_vtable;
    MGSGeneratorAreas_construct(&p->areas);

    {
        /* matching device: preserve the name slot in s3 across the first allocation. */
        register Name **first asm("s3") = (Name **)&p->names;
        asm("" : "+r"(first));
        *first = new Name[count];
    }
    p->count = count;

    {
        /* matching device: reuse s3 for the slot array across the second allocation. */
        register MGSGeneratorSlot **second asm("s3") = &p->slots;
        asm("" : "+r"(second));
        *second = new MGSGeneratorSlot[count];
    }
    p->delay = 0;

    for (int i = 0; i < count; ++i) {
        ((Name *)p->names)[i] = names[i];
    }
}
}
