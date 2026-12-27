#include "common.h"
#include "game/entity/parts.h"

typedef struct Entry Entry;
typedef struct Key { s128 a,b; } Pair;
extern Pair D_0071DE70, D_0071DEA0;
extern s128 D_0071DE90; /* "MessagePipe" */
Entry *entities_find(const Pair *);
void MessagePipe_send(void *, Pair *);

void stationCamera_requestSwitch(void) {
    Pair first = D_0071DE70;
    Entity *entity = (Entity *)entities_find(&first);
    if (entity) {
        MessagePipePart *messages = entity->vtable->query(entity, D_0071DE90);
        if (messages) {
            Pair second = D_0071DEA0;
            MessagePipe_send(messages, &second);
        }
    }
}
