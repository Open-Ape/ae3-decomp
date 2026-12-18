#include "common.h"

typedef struct { s128 position; s128 rows[6]; } Packet;
typedef struct Target Target;
struct Target { void (**vt)(Target *, Packet *); };
typedef struct {
    u8 pad[0x90];
    Target target;
    u8 gap[0x1C];
    s128 rows[6];
    u8 gap110[0x70];
    void **owner;
    s32 counter;
} State;

void func_003787E8(void **, s32, s32, s128);
s32 func_0037A8AC(s32);

void func_00605F50(State *self, s32 key, s32 id, s128 position)
{
    if (func_0037A8AC(key)) {
        Packet packet;
        self->counter = 0;
        packet.position = position;
        packet.rows[0] = self->rows[0];
        packet.rows[1] = self->rows[1];
        packet.rows[2] = self->rows[2];
        packet.rows[3] = self->rows[3];
        packet.rows[4] = self->rows[4];
        packet.rows[5] = self->rows[5];
        self->target.vt[0](&self->target, &packet);
        func_003787E8(self->owner, key, id, position);
    }
}
