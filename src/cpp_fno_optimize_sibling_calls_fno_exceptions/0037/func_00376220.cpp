#include "common.h"
#include "m2c_macros.h"

struct Name {
    u128 a, b;

    ~Name() {}
};
struct Vector { Name *start, *end, *limit; };
struct Block { u8 pad[0x20]; Vector names; };
struct Blocks { Block **first, **last; };
extern "C" void func_00462F48(Vector *, Name *, const Name &);

/* matching device: disable exceptions and sibling calls for the insertion path. */
extern "C" void func_00376220(Blocks **self, const Name *arg)
{
    Block *block = (*self)->last[-1];
    /* matching device: keep the vector address in a0 while accessing the block. */
    register Vector *v asm("a0") = &block->names;

    Name tmp(*arg);
    const Name &value = Name(tmp);
    if (block->names.end != block->names.limit) {
        if (block->names.end)
            *block->names.end = value;
        ++block->names.end;
    } else {
        func_00462F48(v, block->names.end, value);
    }
}
