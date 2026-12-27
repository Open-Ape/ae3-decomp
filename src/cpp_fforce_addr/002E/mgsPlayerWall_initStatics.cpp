/* Static construction of the four weapon entries (the compiler's (initialize, priority) entry).
 * matching device: -fforce-addr loads both halves of a name from one address register. */
#include "common.h"

struct Name {
    u128 lo, hi;
    Name(const Name &other) { *this = other; }
};

/* Field names are inferred: the ammunition of "None" is -1, of the other three 100. */
struct Entry {
    Name name;
    s32 count;
};

extern "C" {
extern const Name D_006FF910, D_006FF930, D_006FF950, D_006FF970;
extern Entry D_00741740[4];
void mgsPlayerWall_initStatics(s32 init, s32 priority);
}

/* Constructs a table entry in place, as the initializer of a global array does. */
inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

void mgsPlayerWall_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        /* matching device: one expression, so that every entry keeps its own temporary. This table is not const. */
        new (&D_00741740[0]) Entry((Entry){ D_006FF910, -1 }),
        new (&D_00741740[1]) Entry((Entry){ D_006FF930, 100 }),
        new (&D_00741740[2]) Entry((Entry){ D_006FF950, 100 }),
        new (&D_00741740[3]) Entry((Entry){ D_006FF970, 100 });
    }
}
