#include "common.h"
#include "m2c_macros.h"

extern void *func_00252CD8(void *, s32, s32);
extern s32 func_00252CF0(void *, u8);
extern void *func_00252D10(void *, s32);
extern void func_00252D28(void *, s32, s32, s32, s32);
extern void **func_00252E1C(void);
extern void func_0026E704(void *, s32);
extern void func_0026E7D8(void *);
extern void func_0026EA64(void *);
extern void func_0048C0C0(void *, s32 *);
extern void *memmove(void *, const void *, u32);

typedef struct {
    s32 id, state;
    s32 *start, *end, *limit;
    s32 *extra[3];
} Queue;

void func_00229604(Queue *input)
{
    /* matching device: retain the receiver in s0 until the active loop begins. */
    register Queue *self asm("s0") = input;
    void *work;
    void *manager = func_00252E1C();
    void *item;
    s32 *pos, *next;

    switch (self->state) {
    case 1:
        if (func_00252CF0(manager, 0) != 0) {
            item = func_00252D10(manager, self->id);
            if (item != NULL) {
                func_00252D28(manager, self->id, M2C_FIELD(item, s32 *, 0x14),
                              1, M2C_FIELD(item, s32 *, 0x18));
                self->state = 2;
            }
        }
        break;
    case 2: {
        void *pending = func_00252E1C();
        /* matching device: advance a separate copy of the iterator in a2. */
        register s32 *current asm("a2");
        pos = self->start;
        current = pos;
        if (pos == self->end)
            break;

        /* matching device: move the queue and manager to s1 and s3 in that order. */
        register Queue *queue asm("s1");
        register void *lookup asm("s3");
        __asm__("move %0,%2\n\tmove %1,%3"
                : "=&r"(queue), "=r"(lookup) : "r"(self), "r"(pending));
        do {
            /* matching device: use a2 for the load in the call delay slot. */
            __asm__("" : "+r"(current));
            item = func_00252CD8(lookup, queue->id, *current);
            if (item != NULL) {
                next = pos + 1;
                if (next != queue->end) {
                    memmove(pos, next, (u8 *)queue->end - (u8 *)next);
                }
                queue->end--;
                func_0048C0C0(&queue->extra, pos);
                func_0026E704(&work, (s32)item);
                func_0026EA64(&work);
                func_0026E7D8(&work);
            } else {
                pos++;
            }
            current = pos;
        } while (pos != queue->end);
        break;
    }
    }
}
