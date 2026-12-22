#include "common.h"

struct Name {
    u128 lo, hi;
};

/* One packed vector, passed by value in a 128-bit register. */
struct Vector {
    u128 q;
};

/* The script: a table of 64-byte entries at +0x70 and the object the entries are sent to. */
struct Script {
    u8 pad[0x480];
    void *target;
};

/* The script seen from one entry on: entry i starts i * 64 bytes further. */
struct EntryView {
    u8 pad[0x70];
    Name name;
    Vector a, b;
};

extern "C" {
/* matching device: the matched definition of func_00383A00 leaves out the unused second vector. */
s32 func_00383A00(Script **self, Name name, Vector a, Vector b);
/* matching device: the matched definition of func_00384324 takes the address of the name and leaves out the vectors. */
void func_00384324(void *target, Name name, Vector a, Vector b);
}

/* Runs one entry: the script handles its own commands first, all others go to the target. */
extern "C" void func_00383B6C(Script **self, s32 index)
{
    /* matching device: byte offset from the script, so that the entry fields keep their offset from its start. */
    EntryView *entry = (EntryView *)((u8 *)*self + index * 64);

    if (func_00383A00(self, entry->name, entry->a, entry->b))
        func_00384324((*self)->target, entry->name, entry->a, entry->b);
}
