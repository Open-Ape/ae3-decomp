#include "common.h"

struct Entry { s32 id; s32 value; };
struct EntryList { Entry *items; s32 count; };
struct Src { u8 data[0x20]; };

extern "C" {
extern Src D_00730A10[];
extern u8 D_00649910[];
void func_0025CC5C(EntryList *l, Src *src) throw();
}

extern "C" s32 func_00146F7C(s32 idx)
{
    if (idx >= 22) {
        return 0;
    }
    s32 n = 0;
    EntryList *l = (EntryList *)operator new(8);
    func_0025CC5C(l, &D_00730A10[idx]);
    for (s32 i = 0; i < l->count; i++) {
        if (D_00649910[l->items[i].id + 0xCC]) {
            n++;
        }
    }
    if (l) {
        if (l->items) {
            operator delete[](l->items);
        }
        operator delete(l);
    }
    return n;
}
