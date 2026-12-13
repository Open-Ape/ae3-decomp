#include "common.h"

typedef struct {
    int unused;
    u64 *data;
    int pad[2];
} Entry;

void func_0028A688(Entry ***obj, int index, u64 value) {
    Entry *entry = **obj;
    entry += index;
    u64 *field = &entry->data[3];
    *field = (*field & ~(0xfffULL << 32)) | ((u64)(value & 0xfff) << 32);
}

void func_0028A6C4(Entry ***obj, int index, u64 value) {
    Entry *entry = **obj;
    entry += index;
    u64 *field = &entry->data[2];
    *field = (*field & ~(1ULL << 34)) | ((u64)(value & 1) << 34);
}
