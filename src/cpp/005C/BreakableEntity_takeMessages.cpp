#include "common.h"
#include "game/entity/BreakableEntity.h"

struct Name { u128 a, b; };
extern "C" {
extern const Name D_007164E0;
extern const char D_00716500[];
int MessagePipe_takeName(void *, const Name &, u128 *);
int MessagePipe_takeText(void *, const char *);
void std_vector_Octaword_pushBack(void *, u128 *);
}

/* Takes messages for the object: set_particle adds a model for one more fragment, kick breaks it at once. */
extern "C" void BreakableEntity_takeMessages(BreakableEntity *p)
{
    u128 out[2];
    Name name = D_007164E0;
    if (MessagePipe_takeName((u8 *)p->messages, name, out)) {
        std_vector_Octaword_pushBack((u8 *)&p->particles, out);
    } else if (MessagePipe_takeText((u8 *)p->messages, D_00716500)) {
        p->life = 0;
        p->damaged = true;
    }
}
