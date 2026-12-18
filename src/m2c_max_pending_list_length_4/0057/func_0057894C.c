#include "common.h"

/* The source has a data pointer at 0x48 followed by a count. */
typedef struct {
    u8 pad00[0x48];
    void *data;
    s32 count;
} Source;

typedef struct {
    void *table;
    s32 actor;
    f32 value;
    s32 state;
    Source *source;
    void *item;
} Object;

void func_0031495C(void **);
void func_00314AE0(void **, void *);
extern u8 D_006B1760[];

/* matching device: --param max-pending-list-length=4 preserves the initialization order. */
void func_0057894C(Object *self, s32 actor, Source *src)
{
    Object *dst = self;
    dst->value = 0;
    /* matching device: keep the first clear before the table setup. */
    __asm__("" : "+r"(dst) : "m"(self->value));
    dst->state = 0;
    self->table = D_006B1760;
    /* matching device: keep the actor store ahead of the saved source pointer. */
    __asm__("" : "+r"(actor));
    self->actor = actor;
    dst->source = src;
    func_0031495C(&self->item);
    if (src->count != 0)
        func_00314AE0(&self->item, src->data);
}
