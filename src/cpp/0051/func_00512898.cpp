#include "common.h"

/* Key layout inferred from the time test and the 64-byte copies. */
struct Key {
    f32 time, value;
    u8 pad[8];
    s128 rows[3];
};
struct Iter {
    Key *p;
    bool operator==(Iter other) const { return p == other.p; }
    bool operator!=(Iter other) const { return !(*this == other); }
};
struct Track {
    s32 pad;
    Iter first, last;
};

extern "C" void func_0025FC98(Key *, const Key *, const Key *, f32);

extern "C" s32 func_00512898(Track *self, Key *out, f32 time) {
    /* matching device: retain a separate base for the last key. */
    register Track *track asm("t4") = self;
    asm("" : "+r"(track));
    /* matching device: assign the first and last pointers to t6 and t3. */
    register Key *first asm("t6") = self->first.p;
    register Key *end asm("t3") = track->last.p;
    Iter it = {first};
    Iter stop = {end};
    if (it == stop) {
        return 0;
    }
    /* matching device: keep the first key and the equality result live, reserving t2. */
    asm("" : : "r"(first), "r"(first == end) : "t2");
    /* matching device: keep the current key in a1. */
    register Key *current asm("a1") = it.p;
    if (time <= current->time) {
        *out = *current;
        return 1;
    }
    while (it != stop) {
        Iter next = {current};
        ++next.p;
        if (next == stop) {
            *out = *current;
            return 1;
        }
        if (time <= next.p->time) {
            func_0025FC98(out, current, next.p, time);
            return 1;
        }
        it = next;
        current = next.p;
    }
    Key *last = track->last.p - 1;
    *out = *last;
    return 1;
}
