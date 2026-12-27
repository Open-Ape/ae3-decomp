#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

M2C_UNK InfTransmitter_setMonkey(s32, void *, M2C_UNK);
M2C_UNK MessagePipe_sendText(s32, M2C_UNK *);
extern s128 D_0071A7D0; /* "MessagePipe" */
extern s128 D_0071A7E0; /* "InfTransmitter" */
extern M2C_UNK D_0071A7F0;

/* A monkey gets on: marks the platform as taken, sends it the message ride and announces the monkey named in the
 * settings. */
void PlatformMonkeyRide_board(void *arg0) {
    Entity *entity;
    Entity *entity2;

    entity = M2C_FIELD(arg0, Entity **, 4);
    MessagePipe_sendText(entity->vtable->query(entity, D_0071A7D0), &D_0071A7F0);
    entity2 = M2C_FIELD(arg0, Entity **, 4);
    M2C_FIELD(arg0, _Bool *, 0x50) = 1;
    InfTransmitter_setMonkey(entity2->vtable->query(entity2, D_0071A7E0), arg0 + 0x30, 1);
}
