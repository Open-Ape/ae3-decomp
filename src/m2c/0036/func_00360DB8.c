#include "common.h"

typedef struct { u128 lo, hi; } Key;
typedef struct {
    u8 pad[8];
    void *table;
    u8 queue[0x18];
    s32 *end;
    s32 *base;
    s32 *limit;
} Owner;
extern void func_00360804(Owner *, Key *);
extern void func_0036D610(void **, const Key *, s32);
extern void func_005B64C8(void *, const s32 *);

void func_00360DB8(Owner *self, const Key *source, s32 value)
{
    Key key;
    /* matching device: keep the input key in s1 during the copy. */
    register const Key *ptr asm("s1") = source;
    /* matching device: save the input pointer before storing the value. */
    asm("" : : "r"(ptr));
    s32 copy = value;
    s32 *end;
    /* matching device: finish the stack value before reading the key. */
    asm("" : : "m"(copy) : "memory");
    key.lo = source->lo;
    /* matching device: read the second half using the saved pointer after the first store. */
    asm("" : "+r"(ptr) : "m"(key.lo));
    key.hi = ptr->hi;
    ptr = &key;
    func_00360804(self, &key);
    end = self->end;
    if (end != self->limit - 1) {
        if (end)
            *end = copy;
        self->end = end + 1;
    } else {
        func_005B64C8(self->queue, &copy);
    }
    func_0036D610(&self->table, ptr, copy);
}
