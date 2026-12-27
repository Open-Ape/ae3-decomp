/* Create an entry (making the manager on first use) and push it on the manager's list. */
#include "common.h"

struct Name {
    u128 a, b;
    Name(const Name &o) : a(o.a), b(o.b) {}
};

struct Entry {
    u8 pad0[0x20];
    Entry *next;
};

struct Mgr {
    u8 pad0[0x5C];
    Entry *head;
};

extern "C" {
extern Mgr *D_00693A58;
extern const Name D_006FA690;
void *MGSItemanEntity_create(Name name);
void MGSItem_construct(Entry *e, u128 a, const Name &b, s32 c, s32 d);
void MGSItem_create(u128 a, Name b, s32 c, s32 d);
}

static inline void Push(Entry *e)
{
    if (e) {
        Mgr *m = D_00693A58;
        e->next = m->head;
        m->head = e;
    }
}

void MGSItem_create(u128 a, Name b, s32 c, s32 d)
{
    if (!D_00693A58) {
        MGSItemanEntity_create(D_006FA690);
    }
    Entry *e = (Entry *)operator new(0x40);
    MGSItem_construct(e, a, b, c, d);
    Push(e);
}
