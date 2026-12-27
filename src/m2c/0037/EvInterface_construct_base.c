#include "common.h"
#include "m2c_macros.h"
void *_Znwj(unsigned);
void *malloc_alloc_oom_malloc(s32 bytes);
void *malloc(unsigned);
extern M2C_UNK EvInterface_vtable;

/* Second copy of the constructor of the event part of an object. */
void EvInterface_construct_base(void *owner) {
    void *head;
    void *tail;
    void *list;
    void *node;

    M2C_FIELD(owner, M2C_UNK **, 0) = &EvInterface_vtable;
    list = _Znwj(0x18);
    M2C_FIELD(list, void **, 0) = NULL;
    node = malloc(0x18);
    if (node == NULL) {
        node = malloc_alloc_oom_malloc(0x18);
    }
    M2C_FIELD(list, void **, 0) = node;
    M2C_FIELD(owner, void **, 4) = list;
    /* matching device: publish the list before initializing its node */
    asm volatile("" ::: "memory");
    M2C_FIELD(node, void **, 4) = 0;
    M2C_FIELD(list, s32 *, 4) = 0;
    M2C_FIELD(list, void **, 0xC) = 0;
    head = M2C_FIELD(list, void **, 0);
    M2C_FIELD(head, void **, 8) = head;
    tail = M2C_FIELD(list, void **, 0);
    M2C_FIELD(list, void **, 0x10) = 0;
    /* matching device: keep space for allocator temporaries */
    u8 storage[32];
    asm volatile("" : "=m"(storage));
    M2C_FIELD(list, void **, 0x14) = 0;
    M2C_FIELD(node, s32 *, 0) = 0;
    M2C_FIELD(tail, void **, 0xC) = tail;
}
