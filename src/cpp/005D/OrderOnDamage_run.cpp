#include "common.h"
#include "game/entity/parts.h"

struct Name {
    u128 a, b;
    Name(const Name &o) : a(o.a), b(o.b) {}
};
struct Obj {
    u8 pad0[0x50];
    Name name;
    u8 list[0x20];
    bool started;
    bool done;
};
extern "C" {
extern const u128 D_00717760; /* "EvInterface" */
Entity *entities_findByName(void *);
void EvInterface_listen(ListenerPart *, Name, bool *);
}

/* Has itself told when the named object is damaged and ends the order when that has happened. */
extern "C" bool OrderOnDamage_run(Obj *p)
{
    if (!p->started) {
        Entity *entity = entities_findByName(p->list);
        if (entity) {
            ListenerPart *listeners = (ListenerPart *)entity->query(D_00717760);
            if (listeners) {
                EvInterface_listen(listeners, p->name, &p->done);
                p->started = true;
            }
        }
    }
    if (p->done) {
        p->done = false;
        p->started = false;
        return true;
    }
    return false;
}
