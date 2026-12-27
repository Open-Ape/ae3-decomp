#include "game/entity/EnvSeHolderEntity.h"

/* The two messages share their output. */
typedef simd::Octaword Name;

extern "C" {
extern const s128 D_00718220, D_00718230;
extern const char D_00718240[], D_00718248[];
void EnvSeHolder_update(void *);
void Octaword_fromText(Name *, const char *);
s32 MessagePipe_takeName(void *, const Name &, Name *);
void EnvSeHolder_setOn(void *, Name *, bool);

void EnvSeHolderEntity_update(EnvSeHolderEntity *self)
{
    Name result, first, second;
    s128 target = D_00718220;
    EnvSeHolder_update(self->query(target));
    s128 source = D_00718230;
    /* matching device: hold the first query receiver in s1 during name construction. */
    register void *service asm("s1") = self->query(source);
    __asm__("" : "+r"(service));
    Octaword_fromText(&first, D_00718240);
    if (MessagePipe_takeName(service, first, &result)) {
        EnvSeHolder_setOn(self->query(target), &result, 0);
    } else {
        /* matching device: reuse s0 after the final source lookup. */
        register void *other asm("s0") = self->query(source);
        __asm__("" : "+r"(other));
        Octaword_fromText(&second, D_00718248);
        if (MessagePipe_takeName(other, second, &result))
            EnvSeHolder_setOn(self->query(target), &result, 1);
    }
}
}
