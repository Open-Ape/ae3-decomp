#include "common.h"

struct Name { u128 first, second; };
extern "C" Name Octaword_fromText(const char *) throw();
extern "C" int strcmp(const char *, const char *) throw();
extern "C" s32 func_0025F0CC(void) throw();
extern "C" s32 func_0025F14C(s32, const Name &) throw();

struct Entry_0010ECFC {
    const char *name;
    const char *path;
    u8 pad[8];
};
struct Obj_0010ECFC {
    u8 pad[0x1D4];
    Entry_0010ECFC *entries;
    s32 count;
};

extern "C" s32 func_0010ECFC(Obj_0010ECFC *self, const char *name)
{
    for (s32 i = 0; i < self->count; i++) {
        if (strcmp(self->entries[i].name, name) == 0) {
            s32 h = func_0025F0CC();
            Name n = Octaword_fromText(self->entries[i].path);
            return func_0025F14C(h, n);
        }
    }
    return -1;
}
