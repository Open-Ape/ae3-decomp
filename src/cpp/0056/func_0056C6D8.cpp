#include "common.h"
#include "mmi.h"

struct Key32 { u128 lo; u128 hi; };
struct Entry { u8 pad[0x10]; f32 value; s32 pad14; bool active; };
struct Inner { u8 pad[0x24]; void *list; };
struct Outer { void *pad; Inner *inner; };

static inline bool operator==(const Key32 &a, const Key32 &b) {
    return EQ128(a.lo, b.lo) && EQ128(a.hi, b.hi);
}

extern "C" {
extern Key32 D_00707440;
Key32 *func_003112A8(Entry *);
void func_00311318(Entry *, s32);
s32 func_0031236C(void *);
Entry *func_00312374(void *, s32);

void func_0056C6D8(Outer *o, bool flag) {
    void *list = o->inner->list;
    for (s32 i = 0; i < func_0031236C(list); i++) {
        Entry *e = func_00312374(list, i);
        Key32 *v = func_003112A8(e);
        Key32 k = D_00707440;
        if (*v == k) {
            if (flag) {
                e->value = 0.0f;
                func_00311318(e, 0);
            } else {
                e->active = false;
                e->value = -1.0f;
            }
        }
    }
}
}
