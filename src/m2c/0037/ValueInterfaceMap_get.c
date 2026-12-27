#include "common.h"

typedef struct { void *node; } Iterator;
typedef struct { u8 pad[16]; void *header; } Owner;

/* The C++ find call takes an iterator result buffer. The map lookup returns a reference. */
Iterator *tree_find_ValueInterface(Iterator *, void *, const void *);
s32 *map_get_ValueInterface(void *, const void *);
void allocator_destruct_base_Char(void *);
void allocator_destruct_Char(void *);
void string_Rep_M_dispose(void *, void *);
void string_constructWithCString(void *, const char *, void *);

/* Gives the changeable value with this name; an unknown name becomes an empty entry and gives nothing. */
s32 ValueInterfaceMap_get(Owner **owner, const char *key)
{
    /* matching device: preserve the aligned slots for keys, iterators and allocators. */
    u8 sp[0x60] __attribute__((aligned(16)));
    s32 result;

    string_constructWithCString(sp, key, sp + 0x10);
    tree_find_ValueInterface((Iterator *)(sp + 0x20), &(*owner)->header, sp);
    *(void **)(sp + 0x30) = (*owner)->header;
    string_constructWithCString(sp + 0x40, key, sp + 0x10);
    result = *map_get_ValueInterface(&(*owner)->header, sp + 0x40);
    string_Rep_M_dispose(*(u8 **)(sp + 0x40) - 12, sp + 0x50);
    allocator_destruct_Char(sp + 0x50);
    allocator_destruct_base_Char(sp + 0x40);
    string_Rep_M_dispose(*(u8 **)sp - 12, sp + 0x50);
    allocator_destruct_Char(sp + 0x50);
    allocator_destruct_base_Char(sp);
    return result;
}
