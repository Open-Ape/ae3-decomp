#include "common.h"
#include "game/objects/Seesaw.h"

typedef struct { s128 position; s128 rows[6]; } Packet;
typedef struct Target Target;
struct Target { void (**vt)(Target *, Packet *); };

void EntityStateMachine_onTouch(void **, s32, s32, s128);
s32 entity_existsAndIsPlayer(s32);

void Seesaw_onTouch(Seesaw *self, s32 key, s32 id, s128 position)
{
    if (entity_existsAndIsPlayer(key)) {
        Packet packet;
        *(s32 *)&self->counter = 0;
        packet.position = position;
        packet.rows[0] = ((s128 *)&self->rows)[0];
        packet.rows[1] = ((s128 *)&self->rows)[1];
        packet.rows[2] = ((s128 *)&self->rows)[2];
        packet.rows[3] = ((s128 *)&self->rows)[3];
        packet.rows[4] = ((s128 *)&self->rows)[4];
        packet.rows[5] = ((s128 *)&self->rows)[5];
        ((void (**)(Target *, Packet *))self->target_vt)[0]((Target *)&self->target_vt, &packet);
        EntityStateMachine_onTouch(self->member, key, id, position);
    }
}
