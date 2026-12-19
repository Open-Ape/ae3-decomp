#include "common.h"

/* Entries advance by eight bytes. The comparison reads the second word as a string. */
typedef struct {
    s32 field0;
    s8 *name;
} Entry;

typedef struct {
    u8 pad[0x34];
    s8 **names;
    Entry **matches;
} Lookup;

void *_Znaj(u32);
void _ZdaPv(void *);
s32 func_0023D940(s8 *, s8 *);
void func_0023DEC0(s8 *, s32 *);

void func_0023DD94(Lookup *self, Entry *entries, s32 size)
{
    s32 info[12] __attribute__((aligned(16)));
    /* matching device: keep the input count and source cursor across allocation. */
    register Entry *current asm("s1") = entries;
    register s32 original asm("s0") = size;
    s32 count = 0;
    Entry **selected = _Znaj(size * sizeof(*selected));

    if (original > 0) {
        /* matching device: move the positive count into s2 before s0 becomes the write cursor. */
        register s32 remaining asm("s2");
        asm("move %0,%1" : "=r"(remaining) : "r"(original));
        Entry **dest = selected;
        do {
            func_0023DEC0(current->name, info);
            /* matching device: keep the decrement after the call. */
            asm("" :: "r"(remaining));
            --remaining;
            if (info[0] & 2) {
                *dest++ = current;
                ++count;
            }
            ++current;
        } while (remaining);
    }

    s8 **names = self->names;
    s32 index = 0;
    while (*names) {
        s32 i = 0;
        s8 *name = *names++;
        if (count > 0) {
            Entry **candidate = selected;
            do {
                if (func_0023D940(name, (*candidate)->name)) {
                    self->matches[index] = *candidate;
                    break;
                }
                ++candidate;
                ++i;
            } while (i < count);
        }
        ++index;
    }
    if (selected)
        _ZdaPv(selected);
}
