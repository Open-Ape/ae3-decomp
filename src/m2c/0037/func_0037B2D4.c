#include "common.h"

typedef struct { void *node; } Iterator;
typedef struct { u8 pad[16]; void *header; } Owner;

/* The C++ find call takes an iterator result buffer. The map lookup returns a reference. */
Iterator *func_005E4C74(Iterator *, void *, const void *);
s32 *func_005E51C4(void *, const void *);
void func_00626C68(void *);
void func_00626C70(void *);
void func_00626D48(void *, void *);
void func_00627128(void *, const char *, void *);

s32 func_0037B2D4(Owner **owner, const char *key)
{
    /* matching device: preserve the aligned slots for keys, iterators and allocators. */
    u8 sp[0x60] __attribute__((aligned(16)));
    s32 result;

    func_00627128(sp, key, sp + 0x10);
    func_005E4C74((Iterator *)(sp + 0x20), &(*owner)->header, sp);
    *(void **)(sp + 0x30) = (*owner)->header;
    func_00627128(sp + 0x40, key, sp + 0x10);
    result = *func_005E51C4(&(*owner)->header, sp + 0x40);
    func_00626D48(*(u8 **)(sp + 0x40) - 12, sp + 0x50);
    func_00626C70(sp + 0x50);
    func_00626C68(sp + 0x40);
    func_00626D48(*(u8 **)sp - 12, sp + 0x50);
    func_00626C70(sp + 0x50);
    func_00626C68(sp);
    return result;
}
