#include "common.h"

typedef struct {
    u8 pad[0x11C];
    s32 a;
    s32 b;
} Data_0028A554;

typedef struct {
    int unused;
    Data_0028A554 *data;
    int pad[2];
} Entry;

extern s32 D_00649DC4;

void func_0028A554(Entry ***obj, int index, s32 *a, s32 *b) {
    Entry **arr = *obj;
    if (index < 0x800) {
        Entry *entry = *arr;
        entry += index;
        *a = entry->data->a;
        *b = entry->data->b;
    } else {
        *a = 0x200;
        *b = D_00649DC4;
    }
}
