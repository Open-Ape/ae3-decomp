#include "common.h"
/* Looks up the current name and returns the data block of the matching entry, or the owner when none matches. */

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: narrow the packed comparison through an integer of the same width. */
static inline s32 Same(v4si a, v4si b)
{
    v4si eq = __builtin_mips5900_pceqw(a, b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)eq);
    __int128_t wide = (__int128_t)packed;
    u64 bits = wide;
    s32 result;
    /* matching device: test the inverted mask without a conditional move. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    v4si v[2];
    Name() {}
    Name(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
    bool IsZero() const { return Same(v[0], (v4si)(s128)0) && Same(v[1], (v4si)(s128)0); }
    bool operator==(const Name &o) const { return Same(v[0], o.v[0]) && Same(v[1], o.v[1]); }
};

struct Entry {
    Name name;
    u8 data[0x20];
};

struct Owner {
    u8 pad0[0x24];
    s32 count;
    u8 pad28[0x18];
    Entry entries[1];
};

extern "C" {
s32 func_00271764(void);
Name func_003714A0(s32, Name);
extern Name D_0071FD00;
}

extern "C" void *func_003A59C0(Owner *self)
{
    Name found = func_003714A0(func_00271764(), D_0071FD00);
    if (found.IsZero())
        return self;
    for (s32 i = 0; i < self->count; i++) {
        if (self->entries[i].name == found)
            return self->entries[i].data;
    }
    return self;
}
