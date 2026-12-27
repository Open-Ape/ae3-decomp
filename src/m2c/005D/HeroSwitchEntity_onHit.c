#include "common.h"
#include "game/entity/parts.h"
#include "game/entity/HeroSwitchEntity.h"

/* The two name lookups reuse a 32-byte return slot. */
typedef struct { s128 a, b; } Name;

s32 isPlayer(s32);
Name Octaword_fromText(const char *);
f32 Timer_get(f32 *);
void MessagePipe_send(void *, const Name *);
extern const char D_00718A50[];
extern s128 D_00718AB0; /* "player" */
extern const char D_00718AC0[];

s32 HeroSwitchEntity_onHit(HeroSwitchEntity *self, Entity *other)
{
    Name name;
    PlayerPart *playerPart;
    s32 matches;
    void *dest;

    matches = 0;
    if (isPlayer((s32)other)) {
        playerPart = other->vtable->query(other, D_00718AB0);
        if (playerPart)
            matches = playerPart->vtable->action(playerPart) == 0x27;
    }

    if (!matches)
        return 0;
    if (!(Timer_get(&self->hitTime) > 0.5f))
        return 0;

    *(s32 *)&self->hitTime = 0;
    self->hit = 1;
    dest = &self->messages[0];
    name = Octaword_fromText(D_00718AC0);
    MessagePipe_send(dest, &name);
    name = Octaword_fromText(D_00718A50);
    MessagePipe_send(dest, &name);
    return 1;
}
