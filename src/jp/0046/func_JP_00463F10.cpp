// A step of the dynamite actor, place 11 of its function table boss_Manager_006A49C0_vtable: hits the player with an
// amount of 80.
#ifdef VERSION_SCPS_15096
#include "common.h"

/* The payload of a hit message. */
struct Hit {
    s128 direction, point;
    f32 amount;
    s128 kind;
    s64 serial;
};

struct Player;
struct PlayerTable {
    void *slots[6];
    s32 (*hit)(Player *self, void *sender, s32 arg2, const Hit *hit);
};
struct Player {
    const PlayerTable *table;
};

extern "C" {
extern s64 D_006A2F28;
Player *getPlayer();
}

static inline s64 nextSerial() { return D_006A2F28++; }

/* Place 14 of the table: nothing to do. */
extern "C" void func_JP_00463F08(void *self)
{
}

extern "C" void func_JP_00463F10(void *self)
{
    Player *player = getPlayer();
    s64 serial = nextSerial();
    Hit hit;

    hit.direction = 0;
    hit.point = 0;
    hit.amount = 80.0f;
    hit.kind = 0;
    hit.serial = serial;
    player->table->hit(player, self, 0, &hit);
}
#endif
