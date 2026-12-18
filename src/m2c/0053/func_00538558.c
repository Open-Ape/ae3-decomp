#include "common.h"

/* The updates distribute the entries over a cycle of 60 units. */
typedef struct {
    void **entries[4];
    s32 phase, remaining;
    u8 active, forward;
    u8 pad1A[6];
    s32 count;
} Group;

s32 func_00428B40(s32);
void func_0038D9CC(void *, s32);
void func_0038DBF8(void **, f32, u8);
void func_0038F10C(void **, f32);
void func_0038F560(void **, f32);
void func_0038F858(void **, f32, f32, f32);

void func_00538558(Group *group, f32 strength, f32 scale)
{
    s32 count = group->count;
    if (count > 0) {
        /* matching device: reserve s2 for the loop index across the entry calls. */
        register s32 i asm("s2") = 0;
        /* matching device: separate the initial index from the count copy. */
        __asm__("" : "+r"(i));
        s32 size = count;
        void ***entry = group->entries;
        do {
            f32 index = (f32)i;
            f32 phase = (60.0f / (f32)size) * index + (f32)group->phase;
            if (phase >= 60.0f)
                phase -= 60.0f;

            f32 value = phase * scale;
            func_0038D9CC(*entry, 8);
            func_0038F10C(*entry, value);
            func_0038F858(*entry, value, 1.0f, 1.0f);
            func_0038F560(*entry, index);
            s32 distance = (s32)phase;
            if (phase > 30.0f)
                distance = func_00428B40((s32)(phase - 60.0f));
            if (distance < 6)
                func_0038DBF8(*entry, (30 - distance) * strength * 0.026666665f + 0.2f, 0);
            else
                func_0038DBF8(*entry, (30 - distance) * strength * 0.013333333f + 0.2f, 0);

            i++;
            entry++;
            size = group->count;
        } while (i < size);
    }

    if (group->active) {
        s32 old = group->phase;
        s32 next;
        if (group->forward) {
            next = old + 2;
            group->phase = next;
            if (next >= 59) {
                next = old - 58;
                /* matching device: keep the wrap separate from the first update. */
                __asm__("" : "+r"(next));
                group->phase = next;
            }
        } else {
            next = old - 2;
            group->phase = next;
            if (next < 2) {
                next = old + 58;
                group->phase = next;
            }
        }
        s32 remaining = group->remaining - 2;
        group->remaining = remaining;
        if (remaining < 2)
            group->active = 0;
    }
}
