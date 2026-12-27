#include "m2c_ee_packed.h"

/* matching device: pack and reduce the comparison lanes in single-instruction helpers. The memory clobber keeps the
   loads that feed the first comparison ahead of the address calculation next to them. */
static inline bool Equal(s128 a, s128 b)
{
    s128 lanes = m2c_ee_pceqw(a, b);
    u64 packed;
    asm("ppach %0,$0,%1" : "=r"(packed) : "r"(lanes) : "memory");
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~packed));
    return result;
}

struct Name {
    s128 a, b;
    bool operator==(const Name &o) const { return Equal(a, o.a) && Equal(b, o.b); }
};
struct Entry {
    Name name;
    s32 id;
    u8 pad24[0xC];
};
struct Manager {
    u8 pad[0x420];
    Entry entries[64];
    s32 count;
};

extern "C" {
extern Manager D_0063DD10;

/* Returns the id stored under the given name, or 0. The search ends once every used entry has been seen. */
s32 enemy_System_findSpawnPlace(const Name *name)
{
    s32 seen = 0;
    for (s32 i = 0; seen < D_0063DD10.count && i < 64; ++i) {
        s32 id = D_0063DD10.entries[i].id;
        if (id)
            ++seen;
        if (D_0063DD10.entries[i].name == *name)
            return id;
    }
    return 0;
}
}
