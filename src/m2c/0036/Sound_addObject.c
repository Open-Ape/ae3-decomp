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
extern void Sound_removeObject(Owner *, Key *);
extern void NameMap_add(void **, const Key *, s32);
extern void deque_pushBackAux_SoundObject(void *, const s32 *);

/* Registers an object with the sound system under a name and replaces an older one of that name; nothing in the game
 * uses it. */
void Sound_addObject(Owner *self, const Key *source, s32 value)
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
    Sound_removeObject(self, &key);
    end = self->end;
    if (end != self->limit - 1) {
        if (end)
            *end = copy;
        self->end = end + 1;
    } else {
        deque_pushBackAux_SoundObject(self->queue, &copy);
    }
    NameMap_add(&self->table, ptr, copy);
}
