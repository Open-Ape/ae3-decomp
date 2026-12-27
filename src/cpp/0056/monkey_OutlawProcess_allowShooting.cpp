#include "common.h"
#include "name_compare.h"

struct Key32 { u128 lo; u128 hi; };
struct Entry { u8 pad[0x10]; f32 value; s32 pad14; bool active; };
struct Inner { u8 pad[0x24]; void *list; };
struct Outer { void *pad; Inner *inner; };

static inline bool operator==(const Key32 &a, const Key32 &b) {
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

extern "C" {
extern Key32 D_00707440;
Key32 *monkeyEvent_getType(Entry *);
void monkeyEvent_restart(Entry *, s32);
s32 monkeyEvents_getCount(void *);
Entry *monkeyEvents_get(void *, s32);

/* Allows or forbids the outlaw all attacks of the type shoot; it is forbidden after the last revolver is gone. */
void monkey_OutlawProcess_allowShooting(Outer *o, bool flag) {
    void *list = o->inner->list;
    for (s32 i = 0; i < monkeyEvents_getCount(list); i++) {
        Entry *e = monkeyEvents_get(list, i);
        Key32 *v = monkeyEvent_getType(e);
        Key32 k = D_00707440;
        if (*v == k) {
            if (flag) {
                e->value = 0.0f;
                monkeyEvent_restart(e, 0);
            } else {
                e->active = false;
                e->value = -1.0f;
            }
        }
    }
}
}
