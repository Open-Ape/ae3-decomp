#include "common.h"

/* Provisional layout. The state holds the function and adjustment of the next step; the two words are always copied
   together. */
typedef struct { s32 word[2]; } State;
typedef struct { u128 lo, hi; } Name;
typedef struct { u8 pad[0x20]; char value[1]; } Entry;
typedef struct { u8 pad[0x40]; Name *name; s32 count; Entry *entry; s32 kind; } Params;
typedef struct { s32 value; } Handle;
typedef struct {
    const u8 *vt;
    void *actor;
    State state;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    Handle handle;
    u8 pad24[0xC];
    u8 matrix[0x60];
    u8 name[0x20]; /* kept as bytes: a quadword member would copy the state as one doubleword */
    f32 limit;
    f32 time;
} Action;

extern const u8 D_006B0E80[];
extern const Name D_00705280, D_007052B0;
extern const State D_007052A0, D_007052D0;
void func_00441F40(void *);
void *func_002716BC(void);
s32 func_003713F8(void *, Name *);
void func_00371424(void *, Name *, s32);
void func_003150D0(Handle *, Entry *);
f32 atoff(const char *);

void func_0055E264(Action *self, void *actor, Params *params, s32 a, s32 b)
{
    State state = {{0, 0}};
    Name key;
    State copy;
    Handle *handle;
    void *table;

    self->vt = D_006B0E80;
    /* matching device: load the actor argument before the matrix address is formed. */
    __asm__("" : "+r"(actor));
    /* matching device: treat the cleared state as one stack block, read back after the registers are saved. */
    __asm__("" : "+m"(state));
    self->actor = actor;
    self->state = state;
    self->f10 = 0;
    self->f14 = 0;
    self->f18 = a;
    self->f1C = b;
    handle = &self->handle;
    self->handle.value = 0;
    func_00441F40(self->matrix);
    self->time = 0;
    table = func_002716BC();
    key = D_00705280;
    if ((u8)func_003713F8(table, &key)) {
        state = D_007052A0;
        self->state.word[0] = state.word[0];
        self->state.word[1] = state.word[1];
        copy.word[0] = state.word[0];
        copy.word[1] = state.word[1];
    } else {
        Name other = D_007052B0;
        s32 enabled = 1;
        /* matching device: set the flag argument before the other two and after the name copy. */
        __asm__("" : "+r"(enabled) : "m"(other));
        func_00371424(table, &other, enabled);
        copy = D_007052D0;
        self->state.word[0] = copy.word[0];
        self->state.word[1] = copy.word[1];
        state.word[0] = copy.word[0];
        state.word[1] = copy.word[1];
        if (params && params->kind == 2 && params->count == 1) {
            func_003150D0(handle, params->entry);
            self->limit = atoff(params->entry->value);
            *(Name *)self->name = *params->name;
        }
    }
}
