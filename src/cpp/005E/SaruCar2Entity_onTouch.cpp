#include "game/entity/SaruCar2Entity.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: a Hit whose two vectors are 128-bit integers keeps the order of the loads and stores. */
struct Message {
    s128 direction, position;
    f32 power;
    s128 kind;
    s64 serial;
};

extern "C" {
Entity *getPlayer(void);
extern s64 D_006A2F28;
extern s128 D_007199F0;
}

/* matching device: pack the low words of two lanes. */
#define pair(a, b) ({ s128 r; __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })

/* When the other object is the player, hits it with the kind D_007199F0, the direction (0, 1, 0, 0) and a new serial. */
extern "C" void SaruCar2Entity_onTouch(SaruCar2Entity *self, Entity *other, s32 otherShape)
{
    if (other != getPlayer())
        return;
    s128 value = (s128)__builtin_mips5900_ppacw((v4si)pair(0.0f, 0.0f), (v4si)pair(1.0f, 0.0f));
    Entity *player = getPlayer();
    Message hit;
    Message *msg = &hit;
    s64 serial = D_006A2F28++;
    hit.position = 0;
    hit.direction = value;
    hit.power = 0.0f;
    hit.kind = D_007199F0;
    msg->serial = serial;
    player->onHit(self, otherShape, (const Hit *)msg);
}
