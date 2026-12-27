#include "common.h"

typedef struct { u8 pad[0x2C]; s32 field; } Object;
typedef struct {
    Object **first, **last, **limit;
    u8 flag;
} Group;

void IfcReviveEx_walkBoxes(Group **);

/* Sets the progress of every point of return back to its first box; called in the first frame of the object. */
void IfcReviveEx_start(Group **self)
{
    Group *group = *self;
    Object **it;
    /* matching device: retain the iterator slot and disable strict aliasing for its updates. */
    Object **volatile cursor = 0;

    group->flag = 1;
    it = group->first;
    cursor = it;
    /* matching device: keep the saved value live through this operation. */
    __asm__ volatile("" : : "r"(it));
    while (it != group->last) {
        Object *p = *it;
        /* matching device: hold the next iterator in t7 until the current field is clear. */
        register Object **next asm("t7") = it + 1;

        cursor = next;
        p->field = 0;
        asm("" : "+r"(next) : "m"(p->field));
        it = next;
    }
    IfcReviveEx_walkBoxes(self);
}
