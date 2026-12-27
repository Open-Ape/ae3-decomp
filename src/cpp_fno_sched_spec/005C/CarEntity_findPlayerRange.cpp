/* matching device: -fno-sched-spec keeps the end pointer reload on the failed lookup path. */
#include "common.h"
#include "game/entity/CarEntity.h"

struct Name {
    u128 a, b;
};
struct Entry {
    u8 pad0[0x10];
    Name name;
};
extern "C" int isTriggerOn(Name);

/* Finds the section of the way on which the player stands, by the range switch that is on; called every frame for the
 * monkey car. */
extern "C" void CarEntity_findPlayerRange(CarEntity *p)
{
    *(Entry **)&p->f2E4 = 0;
    Entry **first = (Entry **)p->links;
    for (s32 i = 0; first != (Entry **)p->linksEnd;) {
        Entry *e = *first;
        if (e && isTriggerOn(e->name)) {
            p->f2E8 = i;
            *(Entry **)&p->f2E4 = e;
            return;
        }

        ++first;
        ++i;
    }
}
