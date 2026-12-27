#include "common.h"
#include "m2c_macros.h"

typedef struct Self Self;
typedef s32 (*Notify)(void **, void *, s32);
typedef s32 (*Update)(void **, void *);

s32 ClutAnimation_update(void *);
void Zenmai_update(Self *);
s32 ThrownEnemy_update(s32);
s128 NavMover_move(void *, s128 *, s32);
void groundGenerator_putOnGround(void *);
void Puppet_setPosition(void *, s128 *);

/* Runs the current state, moves the puppet along the navigation mesh, checks ground height and advances palettes,
 * winding keys and projectiles each frame. */
s32 GroundGenerator_update(u8 *self, void *event)
{
    s128 input;
    s128 result;
    s32 *items;
    s32 id;
    s32 i = 0;
    s32 count;
    void **handler;
    void **receiver;
    u8 *part;

    handler = M2C_FIELD(event, void ***, 4);
    M2C_FIELD(*handler, Notify *, 0x1C)(handler, event, M2C_FIELD(event, s32 *, 0));
    receiver = M2C_FIELD(self, void ***, 0x444);
    M2C_FIELD(*receiver, Update *, 0x40)(receiver, self + 0x444);

    input = M2C_FIELD(M2C_FIELD(self, void **, 0x14), s128 *, 0x40);
    result = NavMover_move(self + 0x350, &input, 1);
    Puppet_setPosition(M2C_FIELD(self, void **, 0x14), &result);
    groundGenerator_putOnGround(M2C_FIELD(self, void **, 0x14));
    __asm__ volatile("" : : "r"(i)); /* matching device: keep the loop counter live across setup. */
    ClutAnimation_update(self + 0x780);
    ClutAnimation_update(self + 0x7D8);
    do {
        part = self + i * 0xD0;
        ++i;
        Zenmai_update((Self *)(part + 0x510));
    } while (i < 3);

    count = 0;
    if (M2C_FIELD(self, s32 *, 0x8D0)) {
        items = (s32 *)(self + 0x8D4);
        do {
            id = *items++;
            if (id) {
                ThrownEnemy_update(id);
            }
            ++count;
        } while (M2C_FIELD(self, s32 *, 0x8D0) && count < 16);
    }
    return 0;
}
