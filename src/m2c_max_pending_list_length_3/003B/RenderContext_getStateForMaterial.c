/* matching device: --param max-pending-list-length=3
 * keeps the slot walk and key stores in order. */
#include "common.h"

/* The key layout follows RenderContext_getState. Slot and group fields are inferred
 * from the 16-byte stride and the low 24 bits of the group count. */
typedef struct Key { f32 f; u32 *data; u32 n, a, b, c; } Key;
typedef struct Table Table;
typedef struct Entry Entry;
typedef struct { f32 value; u32 c; u16 pad; u8 a, b; } Info;
typedef struct { u8 pad[0x1C]; u32 index; } Item;
typedef struct { Item *item; u8 pad[12]; } Slot;
typedef struct { u32 pad; u32 count; Slot *slots; } Group;
typedef struct { Info *info; u32 pad; Group *group; } Object;
typedef struct { u8 pad[32]; f32 value; } Offset;

Entry *RenderContext_getState(Table *, Key *);

/* Finds or makes the drawing state for a material of a model (at most 16 textures); an optional setting shifts its
 * place in the order. */
Entry *RenderContext_getStateForMaterial(Table *table, Object *obj, const Offset *offset)
{
    Key k;
    /* The frame has 64 bytes between data and the return address.
     * As in the original, at most 16 non-sentinel indices may be supplied. */
    u32 data[16];
    /* matching device: keep the accepted index count in t3. */
    register u32 count asm("t3") = 0;
    Group *group = obj->group;

    /* matching device: mask the slot count in t7 before testing it. */
    register u32 n asm("t7");
    asm("srl %0,%1,8" : "=r"(n) : "r"(group->count << 8));
    /* matching device: keep the slot count in t7 for the stride. */
    asm("" : : "r"(n));

    Info *info = obj->info;

    if (n) {
        u32 *next = data;
        Slot *p = group->slots;
        Slot *end = p + n;

        /* matching device: keep the sentinel separate from the count. */
        register u32 invalid asm("t2") = (u32)-1;
        asm("" : "+r"(invalid));
        do {
            u32 i = p->item->index;
            if (i != invalid) {
                *next++ = i;
                ++count;
            }
        } while (++p != end);
    }
    k.f = info->value;
    k.data = data;
    k.n = count;
    k.a = info->a;
    /* matching device: retain the second byte in t6. */
    register u32 b asm("t6") = info->b;
    asm("" : "+r"(b));
    k.b = b;
    k.c = info->c;
    if (offset)
        k.f += offset->value;
    return RenderContext_getState(table, &k);
}
