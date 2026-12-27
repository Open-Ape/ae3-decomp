#include "common.h"

/* Layout inferred from the sixteen slots, each with a name and two initial vectors. */
struct Name { u128 lo, hi; };
struct Slot { Name name; s128 start, end; };
struct Table {
    Name name;
    void *handle;
    u8 *data;
    s32 a, b;
    u8 *names[16];
    Slot slots[16];
    bool active;
    s32 c, d, e, f, g;
};

extern "C" {
extern const char D_0071CE20[];
void *Exdbtrap_blut_getTypeName();
void *configPool_findTable(const char *, void *);
u8 *Exdbtrap_blut_findRow(void *, const Name &);
s128 simd_Vector_make(f32, f32, f32, f32);

/* Prepares the data behind a command list: its row of the table, pointers to the sixteen texts, empty lines and
 * counters. */
void TrapBlutData_construct(Table *self, const Name &name)
{
    Name key;
    /* matching device: preserve the two halves for both name copies. */
    register u128 lo asm("t6") = name.lo;
    register u128 hi asm("t7") = name.hi;
    self->name.hi = hi;
    key.hi = hi;
    key.lo = lo;
    self->name.lo = lo;
    self->handle = configPool_findTable(D_0071CE20, Exdbtrap_blut_getTypeName());
    self->data = Exdbtrap_blut_findRow(self->handle, key);
    self->a = 0;
    self->b = 0;
    Slot *slot = self->slots;
    s32 i = 15;
    do {
        Name empty;
        empty.lo = 0;
        empty.hi = 0;
        slot->name = empty;
        s128 v = simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
        slot->start = slot->end = v;
        ++slot;
    } while (--i != -1);
    u8 *data = self->data;
    self->active = false;
    self->e = 0;
    self->names[15] = data + 0x100;
    self->names[0] = data + 0x20;
    self->names[1] = data + 0x40;
    self->names[2] = data + 0x120;
    self->names[3] = data + 0x140;
    self->names[4] = data + 0x160;
    self->names[5] = data + 0x180;
    self->names[6] = data + 0x1A0;
    self->names[7] = data + 0x1C0;
    self->names[8] = data + 0x1E0;
    self->names[9] = data + 0x200;
    self->names[10] = data + 0x60;
    self->names[11] = data + 0x80;
    self->names[12] = data + 0xA0;
    self->names[13] = data + 0xC0;
    /* matching device: retain the final pointer before clearing the tail fields. */
    __asm__ volatile("" : : "r"(data + 0xE0) : "memory");
    self->names[14] = data + 0xE0;
    self->d = 0;
    self->c = 0;
    self->f = 0;
    /* matching device: leave the last clear in the return sequence. */
    __asm__ volatile("");
    self->g = 0;
}
}
