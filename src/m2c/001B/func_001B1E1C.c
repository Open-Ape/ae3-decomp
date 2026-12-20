#include "common.h"

/* The two inputs to func_00277138 are local copies of 32-byte records. */
typedef int Words __attribute__((vector_size(16)));
typedef struct { Words lo, hi; } Name;

/* Inferred from the count check and the offsets passed to the setup calls. */
typedef struct {
    u8 pad[0x38];
    s32 *entries;
    s32 count;
} Table;

typedef struct {
    u8 pad[0x34];
    void *body;
    u8 pad38[0x84 - 0x38];
    Table *table;
    u8 pad88[0x64C - 0x88];
    f32 x, y;
    s32 mode;
    u8 pad658[8];
    void **handler;
    u8 steps[0x6FC - 0x664];
    f32 scale;
    u8 pad700[0xC0];
    u8 data[0x88];
    u8 state[4];
} Object;

extern void func_0017CFE8(void *, s32);
extern s32 func_0018B5E8(void *, s32);
extern void func_00239624(void *);
extern s32 func_00277138(void *, Name *, Name *);
extern f32 D_00635488;
extern u8 D_006ACCD8[];
extern Name D_006D50D0, D_006D50F0;
extern s8 D_00735050;
extern void *D_00735150;

void func_001B1E1C(s32 arg0, s32 arg1, Object *self)
{
    if (!D_00735050) {
        D_00735150 = D_006ACCD8;
        D_00735050 = 1;
    }
    func_00239624(self->data);
    self->scale = D_00635488 * 40.0f;
    self->y = 0.5f;
    self->x = 0.5f;
    self->mode = 1;
    self->handler = &D_00735150;
    func_0018B5E8(self->steps, 3);

    Name second, first;
    Name *b = &second, *a = &first;
    *b = D_006D50D0;
    *a = D_006D50F0;
    func_00277138(self->body, &first, &second);

    Table *table = self->table;
    s32 id = table->count > 0 ? table->entries[0] : 0;
    func_0017CFE8(self->state, id);
}
