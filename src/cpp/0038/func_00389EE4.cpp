#include "common.h"

struct Entry {
    u8 pad[0x20];
    f32 threshold;
};

struct State {
    Entry *entries[20];
    s32 count;
    u8 pad[0x4C];
    s128 value;

    f32 x() const {
        f32 bits;
        /* matching device: extract signed low word of the packed vector. */
        asm("sll %0,%1,0" : "=r"(bits) : "r"(value));
        return bits;
    }
    bool arrived(f32 prev, f32 now) const {
        return prev != x() && now == x();
    }
    bool left(f32 prev, f32 now) const {
        return prev == x() && now != x();
    }
};

extern "C" s32 func_00389698(Entry *, s32);
extern "C" void func_003896AC(Entry *);

extern "C" void func_00389EE4(State *self, f32 prev, f32 now) {
    for (s32 i = 0; i < self->count; ++i) {
        Entry *entry = self->entries[i];
        if (entry) {
            bool hit = false;
            if (prev == 0 && now != 0) {
                if (func_00389698(entry, 1)) hit = true;
            } else if (prev != 0 && now == 0) {
                if (func_00389698(entry, 2)) hit = true;
            } else if (self->arrived(prev, now)) {
                if (func_00389698(entry, 3)) hit = true;
            } else if (self->left(prev, now)) {
                if (func_00389698(entry, 4)) hit = true;
            } else if (prev < entry->threshold && now >= entry->threshold) {
                if (func_00389698(entry, 5)) hit = true;
            } else if (now < entry->threshold && prev >= entry->threshold)
                hit = func_00389698(entry, 6);
            if (hit)
                func_003896AC(entry);
        }
    }
}
