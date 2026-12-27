/* The two virtual calls check a state before the squared distance test. */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));

int getPlayer(void);
extern s128 D_00708250; /* "player" */

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: extract the low float lane through a general register. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

s32 player_calmsMonkeys(s128 point)
{
    Entity *player = (Entity *)getPlayer();
    PlayerPart *playerPart = player->vtable->query(player, D_00708250);
    if (playerPart->vtable->action(playerPart) != 3 && playerPart->vtable->action(playerPart) != 4)
        return 0;

    Vec position = (Vec)player->position;
    Vec delta = __builtin_mips5900_vsub(15, position, (Vec)point, position);
    Vec d = __builtin_mips5900_vmul(15, delta, delta, delta);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX((s128)d) < 10000.0f;
}
