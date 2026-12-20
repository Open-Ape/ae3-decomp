#include "common.h"

/* Four quadwords are copied from the returned matrix for each entry. */
struct Mat {
    s128 rows[4];
};
struct Entry {
    u8 pad[0x20];
    s128 a, b, c;
};
struct Table {
    u8 pad[0x100];
    Entry *items[16];
    s32 count;
};

extern "C" {
void func_00441F40(Mat *);
Mat *func_00359E74(Mat *, s128);
void func_0028572C(s32, s128, Mat *, s128, s32, s32);

void func_00544868(Table *self, s32 arg) {
    Mat copy, tmp;
    for (s32 i = 0; i < self->count; ++i) {
        Entry *entry = self->items[i];
        s128 b = entry->b;
        func_00441F40(&tmp);
        copy = *func_00359E74(&tmp, b);
        s128 c = entry->c;
        func_0028572C(1, entry->a, &copy, c, arg, i);
    }
}
}
