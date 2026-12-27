#include "common.h"
#include "game/entity/InfraredRaysEntity.h"

/* Inferred from the pointer range, event tests and two 32-byte name buffers. */
struct Name { u128 lo, hi; };
struct List { void **start, **end; };

extern "C" {
extern const char D_00719130[], D_00719140[];
s32 MessagePipe_takeText(void *, const char *);
void vector_checkIndex_EntityModel(List *, u32);
void Octaword_fromText(Name *, const char *);
void EntityModel_sendMessage(void *, const Name &);

/* Shows or hides the ray when a script or another object has sent disp_on or disp_off; called in every update. */
void InfraredRaysEntity_passDisplayMessage(InfraredRaysEntity *self)
{
    Name secondName, firstName;
    const char *one = D_00719130;
    const char *two;
    const char *first;
    const char *second;
    u32 i, j;
    if (!MessagePipe_takeText((u8 *)&self->messages[0], one))
        goto other;
    first = one;
    i = 0;
check:
    if (i < (u32)((void **)self->modelsEnd - (void **)self->models))
        goto body;
done:
    /* matching device: keep the shared exit before the two loop bodies. */
    __asm__ volatile("");
    return;
body:
    {
        Name *slot = &firstName;
        vector_checkIndex_EntityModel((List *)&self->models, i);
        /* matching device: form the name address in the call delay slot. */
        __asm__ volatile("" : : "r"(slot));
        /* matching device: use byte offsets in both loops to keep the base in t7. */
        void *item = *(void **)((u8 *)(void **)self->models + (i++ << 2));
        Octaword_fromText(slot, first);
        EntityModel_sendMessage(item, *slot);
    }
    goto check;
other:
    two = D_00719140;
    if (!MessagePipe_takeText((u8 *)&self->messages[0], two))
        goto done;
    second = two;
    j = 0;
check2:
    if (j >= (u32)((void **)self->modelsEnd - (void **)self->models))
        goto done;
    vector_checkIndex_EntityModel((List *)&self->models, j);
    void *item = *(void **)((u8 *)(void **)self->models + (j++ << 2));
    Octaword_fromText(&secondName, second);
    EntityModel_sendMessage(item, secondName);
    goto check2;
}
}
