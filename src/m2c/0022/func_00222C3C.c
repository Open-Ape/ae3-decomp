/* Apply one flag to every entry's resource and to the three fixed resources. */
#include "common.h"

typedef struct Entry {
    s32 res;
    u8 pad4[0x10];
} Entry;

typedef struct Obj {
    u8 pad0[0xC];
    u8 set[0x20];
    Entry *entries;
    s32 count;
} Obj;

extern u8 D_006E5048[];
extern u8 D_006E5058[];
extern u8 D_006E5068[];

void func_002A9030(void *set, void *res, u8 on);

void func_00222C3C(Obj *self, u8 on)
{
    s32 i;

    for (i = 0; i < self->count; i++) {
        func_002A9030(self->set, (void *)self->entries[i].res, on);
    }
    func_002A9030(self->set, D_006E5048, on);
    func_002A9030(self->set, D_006E5058, on);
    func_002A9030(self->set, D_006E5068, on);
}
