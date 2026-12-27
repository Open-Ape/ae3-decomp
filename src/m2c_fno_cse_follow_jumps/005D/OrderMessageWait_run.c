/* matching device: -fno-cse-follow-jumps for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
void **entities_find();
typedef struct { s128 a, b; } Name;
s32 MessagePipe_take(s32, const Name *);
extern s128 D_00717730; /* Looks each frame whether the object has received the message, takes it out and ends the order; without the object it
 * goes on waiting. */
/* "MessagePipe" */

s32 OrderMessageWait_run(void *arg0) {
    MessagePipePart *messages;
    s32 var_t7;
    Entity *entity;

    entity = entities_find(arg0 + 0x50);
    var_t7 = 0;
    if (entity != NULL) {
        messages = entity->vtable->query(entity, D_00717730);
        if (messages != 0) {
            Name n = M2C_FIELD(arg0, Name *, 0x70);
            var_t7 = MessagePipe_take(messages, &n);
        } else {
            var_t7 = 0;
        }
    }
    return var_t7;
}
