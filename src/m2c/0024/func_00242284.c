#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack float pairs with two ppacw instructions before the final shuffle. */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: preserve the float bit patterns when packing a pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: preserve the float bit patterns when packing a pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* Inferred from the indexed surface lookup and the two result vectors. */
typedef struct { u8 pad[12]; u32 flags; } Surface;
typedef struct { u8 pad[0x2C]; Surface *surfaces; } Group;
typedef struct { u8 pad[8]; Group *group; } Item;
typedef struct { u8 pad[0x18]; Item *items; } Table;
typedef struct {
    f32 distance;
    s32 index;
    u8 pad;
    u8 mask;
    u16 padA;
    void *fieldC, *field10, *field14, *field18;
    v4si values[2];
} Result;
typedef struct { Table *table; u8 pad[0x14]; Result *result; } Object;

s32 func_00242284(Object *obj, s32 code, u16 *index, s32 arg, f32 *a, f32 *b)
{
    /* matching device: keep the incoming object separate from the surface address. */
    asm("" : "+r"(obj));
    Result *r = obj->result;
    f32 d = b[3];
    if (d < r->distance) {
        Surface *s = &obj->table->items[code >> 16].group->surfaces[*index];
        if (!(r->mask & (u8)s->flags)) {
            void *other = r->field18;
            v4si first = Vec4(b[0], b[1], b[2], d);
            /* matching device: release t4 between the two vector packs. */
            asm volatile("" ::: "t4");
            v4si second = Vec4(a[0], a[1], a[2], a[3]);

            r->field14 = other;
            /* matching device: finish the link write before reading the previous link. */
            asm("" : "+r"(r) : : "memory");
            /* matching device: keep the old link live until the second pack completes. */
            asm volatile("" : "+r"(other));
            /* matching device: reuse t4 for the previous link. */
            register void *prev asm("t4") = r->field10;
            /* matching device: use t6 for the full flag word after testing its low byte. */
            register u32 bits asm("t6");
            /* matching device: schedule the word load independently of the vector write. */
            asm("lw %0,%1" : "=r"(bits) : "m"(s->flags));
            /* matching device: defer the vector write until the link has loaded. */
            asm("" : "+r"(first) : "r"(prev));
            r->values[0] = first;
            /* matching device: extract the index after writing the first vector. */
            asm("" : "+r"(bits) : "m"(r->values[0]));
            r->fieldC = prev;
            r->distance = d;
            r->index = (bits >> 8) & 0xFFFF;
            r->values[1] = second;
        }
    }
    return 1;
}
