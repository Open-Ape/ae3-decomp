#include "common.h"

typedef struct Obj0023DB18 {
    void *vtbl;
    u8 pad04[0xC];
    u128 name[2];
    void *owner;
    const char **table;
    u8 *flags;
    s32 count;
} Obj0023DB18;

void *_Znaj(u32);
void *memset(void *, s32, u32);
void func_0023DD94(Obj0023DB18 *, void *, s32);
extern char D_006AEB08[];

/* The constructor is kept twice in retail (base-object and complete-object copies). */
static inline __attribute__((always_inline)) void construct(Obj0023DB18 *self, const u128 *name, void *owner,
                                                            s32 arg, const char **table, u8 start) {
    self->name[0] = name[0];
    self->name[1] = name[1];
    self->vtbl = D_006AEB08;
    self->owner = owner;
    self->table = table;
    self->flags = NULL;
    self->count = 0;
    {
        const char **p = table;

        while (*p++ != NULL) {
            self->count++;
        }
    }
    self->flags = _Znaj(0x80);
    memset(self->flags, 0, 0x80);
    if (start) {
        func_0023DD94(self, owner, arg);
    }
}

void func_0023DB18(Obj0023DB18 *self, const u128 *name, void *owner, s32 arg, const char **table, u8 start) {
    construct(self, name, owner, arg, table, start);
}

void func_0023DC00(Obj0023DB18 *self, const u128 *name, void *owner, s32 arg, const char **table, u8 start) {
    construct(self, name, owner, arg, table, start);
}
