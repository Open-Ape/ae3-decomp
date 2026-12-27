#include "common.h"
#include "game/entity/parts.h"

typedef struct { s128 a, b; } Name;
Entity *entities_find(const Name *);
void MessagePipe_sendName(void *, const Name *, const Name *);
extern s128 D_00719260; /* Puts a message with a second name as its value into the mailbox of the object with the given name; tells whether
 * that object exists and has a mailbox. */
/* "MessagePipe" */

s32 messagePipe_sendNameToEntity(const Name *a, const Name *b, const Name *c)
{
    Name x, y, z;
    x = *a;
    y = *b;
    z = *c;
    Entity *obj = entities_find(&x);
    /* matching device: keep the result flag in t7 until the epilogue. */
    register s32 ok asm("t7") = 0;
    if (obj) {
        MessagePipePart *messages = obj->vtable->query(obj, D_00719260);
        ok = 0;
        if (messages) {
            MessagePipe_sendName(messages, &y, &z);
            ok = 1;
        }
    }
    return ok;
}
