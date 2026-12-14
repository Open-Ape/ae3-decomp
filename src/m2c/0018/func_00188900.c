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
    u8 pad[8];
    void *anim;
    Table *table;
} Obj;

void func_00276DF4(void *, void *, s32, s32);

s32 func_00188900(Obj *self) {
    func_00276DF4(self->anim, Get(self->table, 2), 0, 0);
    return 0;
}
