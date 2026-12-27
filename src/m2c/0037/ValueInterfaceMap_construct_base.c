#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void *malloc_alloc_allocate(u32);

/* Copy of the constructor for derived classes: an empty collection of named values. */
void ValueInterfaceMap_construct_base(void **owner) {
    /* matching device: preserve the allocator scratch space. */
    u8 scratch[0x20];

    /* matching device: keep the first self-link in t6 until the owner is set. */
    register void *first asm("t6");
    void *last;
    void *allocation;
    void *node;
    void *obj;
    void *links;

    /* matching device: save ra before moving the owner to a saved register. */
    asm volatile("" : : : "ra");

    allocation = _Znwj(0x1C);
    M2C_FIELD(allocation, s32 *, 4) = 0;
    obj = allocation;
    M2C_FIELD(allocation, s32 *, 8) = 0;
    links = allocation + 0x10;
    M2C_FIELD(allocation, s32 *, 0xC) = 0;
    M2C_FIELD(allocation, void **, 0x10) = NULL;
    node = malloc_alloc_allocate(0x18);
    M2C_FIELD(obj, void **, 0x10) = node;
    M2C_FIELD(links, s32 *, 4) = 0;
    M2C_FIELD(node, void **, 4) = 0;
    M2C_FIELD(obj, s32 *, 0) = 1;
    first = M2C_FIELD(obj, void **, 0x10);

    *owner = obj;
    M2C_FIELD(first, void **, 8) = first;
    /* matching device: limit scheduling across this point. */
    while (0) {}
    M2C_FIELD(node, s32 *, 0) = 0;
    last = M2C_FIELD(obj, void **, 0x10);
    M2C_FIELD(last, void **, 0xC) = last;
}
