#include "common.h"

template <class _Tp>
struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    u32 size() const { return _M_finish - _M_start; }
    _Tp &operator[](u32 n) { return *(_M_start + n); }
};

struct Entry_005136FC {
    u8 pad0[0x20];
    char name[0x20];
};

struct Obj_005136FC {
    u8 pad0[0x20];
    vector<Entry_005136FC *> entries;
};

extern "C" u32 strlen(const char *);
extern "C" int strncmp(const char *, const char *, u32);

extern "C" s32 func_005136FC(Obj_005136FC *self, const char *name)
{
    u32 len = strlen(name);
    u32 i = 0;
    goto test;
body:
    if (strncmp(self->entries[i]->name, name, len) == 0)
        return i;
    i++;
test:
    if (i < self->entries.size())
        goto body;
    return -1;
}
