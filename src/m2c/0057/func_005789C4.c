#include "common.h"

/* Inferred from the count and the 32-byte entries consumed by the two slots. */
typedef struct {
    u8 pad[0x48];
    s128 *data;
    s32 count;
} Source;

typedef struct {
    void *table;
    s32 actor, value, state;
    Source *source;
    void *first;
    u8 pad18[8];
    void *second;
    u8 pad24[12];
    s128 matrix[4];
} Object;

extern u8 D_006B1740[];
void func_0031495C(void **);
void func_00314AE0(void **, void *);
void func_003150D0(void **, const s128 *);
void func_00315158(void **, void *, s128);
void func_00441F40(void *);

void func_005789C4(Object *self, s32 actor, Source *src)
{
    self->value = 0;
    void **first = &self->first;
    self->table = D_006B1740;
    Object *dst = self;
    /* matching device: address the second slot through the saved receiver. */
    __asm__("" : "+r"(dst));
    /* matching device: keep the table write ahead of the actor and state stores. */
    __asm__ volatile("" ::: "memory");
    /* matching device: separate the two slot address calculations. */
    while (0) {}
    void **second = &dst->second;
    self->actor = actor;
    dst->source = src;
    dst->state = 0;
    func_0031495C(first);
    dst->second = 0;
    func_00441F40(dst->matrix);

    if (src->count > 0)
        func_00314AE0(first, src->data);

    s32 count = src->count;
    if (count >= 3) {
        s128 *data = src->data;
        func_00315158(second, data + 2, data[4]);
        return;
    }
    if (count == 2)
        func_003150D0(second, src->data + 2);
}
