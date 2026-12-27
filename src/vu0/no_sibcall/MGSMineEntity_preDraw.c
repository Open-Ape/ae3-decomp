#include "common.h"
#include "game/entity/MGSMineEntity.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    u8 pad0[0x1C4];
    f32 f1C4;
} Owner;

v4sf mgsPlayer_getPosition(void);
f32 Vector_dot(v4sf, v4sf);
void collision_addSphere(s32, v4sf, f32, MGSMineEntity *, s32);

void MGSMineEntity_preDraw(MGSMineEntity *p)
{
    v4sf d;

    d = __builtin_mips5900_vsub(15, mgsPlayer_getPosition(), *(v4sf *)&p->place, d);
    if (!(Vector_dot(d, d) > 360000.0f)) {
        *(v4sf *)&p->position = *(v4sf *)&p->place;
        collision_addSphere(4, *(v4sf *)&p->place, ((Owner *)p->record)->f1C4, p, 0);
    }
}
