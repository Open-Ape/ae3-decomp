#include "common.h"
#include "m2c_ee_packed.h"

struct Key { u128 lo, hi; };
struct Matrix { s128 row[4]; };

/* Layout inferred from the matrix, position and scale reads. */
struct Entry {
    s128 pos;
    u8 pad10[0x40 - 0x10];
    f32 factor, scale, x, y;
    u8 pad50[0x60 - 0x50];
    Matrix matrix;
};

struct Self {
    u8 pad0[0x58];
    s32 base;
    Entry **begin, **end;
    u8 pad64[4];
    u8 data[0x108 - 0x68];
    s32 handle;
    Key *first, *last, *limit;
    s32 count;
};

extern "C" {
void func_0028572C(s32, s128, Matrix *, s128, Self *, s32);
void func_003785C8(s32);
void func_005DBCD8(void *);
void func_005DBF50(Key *, Key *, s32);
Key *func_005DBFE4(Key *, Key *, Key *, s32);
}

/* matching device: count 32-byte keys from the byte span before scaling the pointer decrement. */
static inline void Clear(Self *self, Key *first, Key *last)
{
    Key *tail = func_005DBFE4(last, self->last, first, 0);
    s32 count = (s32)((u8 *)last - (u8 *)first) >> 5;
    func_005DBF50(tail, self->last, 0);
    self->last -= count;
}

/* matching device: -fno-optimize-sibling-calls keeps the final call before the epilogue. */
extern "C" void func_005DAF44(Self *self)
{
    ++self->count;
    func_005DBCD8(self->data);
    Clear(self, self->first, self->last);
    s32 i = 0;
    Entry **it = self->begin;
    Entry **cursor = it;
    while (it != self->end) {
        Entry *entry = *it;
        /* matching device: pack the scale components with ppacw. */
        f32 x = entry->x;
        f32 y = entry->y;
        s128 xy = m2c_ee_ppacw_bits(y, x);
        s128 zw = m2c_ee_ppacw_bits(1.0f, entry->factor * entry->scale);
        s128 size = m2c_ee_ppacw(zw, xy);
        func_0028572C(1, entry->pos, &entry->matrix, size, self, self->base + i);
        ++i;
        /* matching device: preserve the iterator on the stack across the matrix call. */
        __asm__("" : "+m"(cursor));
        it = ++cursor;
    }
    func_003785C8(self->handle);
}
