#include "common.h"

typedef struct {
    u8 pad[0x38];
    void **entries;
    s32 count;
} Table;

static inline void *Get(Table *t, s32 i) {
    return i < t->count ? t->entries[i] : 0;
}

typedef struct {
    u8 pad[0x20];
    void *anim;
    u8 pad24[0x78 - 0x24];
    Table *table;
    u8 pad7C[0x6ED - 0x7C];
    u8 flag;
} Obj;

void func_00276DF4(void *, void *, s32, s32);

void func_0019F698(Obj *self) {
    self->flag = 1;
    func_00276DF4(self->anim, Get(self->table, 2), 0, 0);
}
