/* matching device: limit the pending memory list to 3 for the name copies. */
#include "common.h"
#include "game/entity/parts.h"

typedef struct { s128 a, b; } Name;
Entity *entities_find(const Name *);
void MessagePipe_send(void *, const Name *);
extern s128 D_00719800; /* Sends a message to the object with the given name; returns 1, or 0 if the object or its pipe does not exist. */
/* "MessagePipe" */

s32 messagePipe_sendToEntity(const Name *a, const Name *b)
{
    Name x, y;
    /* matching device: form the second name address in s0 before the lookup. */
    register Name *second asm("s0") = &y;
    asm("" : : "r"(second));

    x = *a;
    y = *b;
    Entity *obj = entities_find(&x);
    /* matching device: keep the result flag in t7 until the epilogue. */
    register s32 ok asm("t7") = 0;
    if (obj) {
        MessagePipePart *messages = obj->vtable->query(obj, D_00719800);
        if (messages) {
            MessagePipe_send(messages, second);
            ok = 1;
        } else {
            ok = 0;
        }
    }
    return ok;
}
