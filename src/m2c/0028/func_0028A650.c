#include "common.h"

typedef struct {
    int unused;
    u64 *data;
    int pad[2];
} Entry;

void func_0028A650(Entry ***obj, int index, u64 value) {
    Entry *entry = **obj;
    entry += index;
    u64 *field = &entry->data[3];
    *field = (*field & ~(3ULL << 19)) | ((u64)(value & 3) << 19);
}
