#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector subtractions. */
typedef float Vec __attribute__((vector_size(16)));

/* Field names are inferred from the resets here and from the calls that read them. */
struct Config {
    u8 pad[0x344];
    f32 minimum;
    u8 pad348[0x30];
    f32 reach;
};
struct Part;
struct PartMethods {
    void *destroy;
    s32 (*id)(Part *);
    u8 pad8[0x40];
    s32 (*locate)(Part *, s128, s128 *);
};
struct Part { PartMethods *vt; };
struct Player;
struct PlayerMethods { u8 pad[8]; Part *(*find)(Player *, s128); };
struct Player { PlayerMethods *vt; };
struct Aim {
    Config *config;
    u8 pad4[4];
    bool active;
    u8 pad9[3];
    s32 state;
    s32 kind;
    u8 pad14[0x1D];
    bool blocked;
    u8 pad32[2];
    s32 frames;
    f32 elapsed;
    u8 tracked;
    u8 pad3D[3];
    f32 delay;
    u8 near, guided;
    u8 pad46[2];
    void *target;
};

extern "C" {
extern u8 preference_hideAll, preference_monkey_debug;
extern f32 game_pictureTime;
extern s128 D_00708250, D_007082B0;
Player *getPlayer();
s32 player_isSuperMonkey(void);
Vec entity_getHeadPosition(Player *);
s32 player_calmsMonkeys(s128);
void memory_watch(Aim *, s128, s128, void *, s128, s32);
f32 Vector_dot(Vec, Vec);
s32 memory_isInSight(Aim *, s128, s128, s128, s32, bool, u8, bool);
void memory_remember(Aim *, s128, void *, s128);
}

static inline f32 distance2(s128 a, s128 b)
{
    Vec d = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)b);
    return Vector_dot(d, d);
}

static inline bool assist()
{
    return preference_monkey_debug && !preference_hideAll;
}

/* Tests the point against the aim and records the target when it is hit. */
static inline s32 consider(Aim *self, s128 from, s128 direction, void *target, s128 point, s32 id, bool full)
{
    f32 distance = distance2(point, from);
    f32 reach = self->config->reach;
    s32 hit = distance < reach * reach;
    if (!hit)
        hit = memory_isInSight(self, from, direction, point, id, full, 0, assist());
    if (hit)
        memory_remember(self, from, target, point);
    return hit;
}

static inline bool outside(Aim *self, s128 from, void *target, s128 point, s32 id)
{
    if (id < 5 || self->state == 1)
        return false;
    f32 distance = distance2(point, from);
    f32 minimum = self->config->minimum;
    s32 far = minimum * minimum < distance;
    if ((u8)far)
        return false;
    memory_remember(self, from, target, point);
    return true;
}

static inline void lock(Aim *self)
{
    self->kind = 1;
    self->blocked = false;
    self->frames = 0;
    self->elapsed = 0;
    self->tracked = 0;
    self->near = 0;
    self->guided = 0;
    self->target = 0;
}

extern "C" void memory_watchPlayer(Aim *self, s128 from, s128 direction)
{
    Player *player = getPlayer();
    Part *body = player->vt->find(player, D_00708250);
    Part *head = player->vt->find(player, D_007082B0);
    s32 id = body->vt->id(body);
    s32 special = player_isSuperMonkey();
    bool forced = false;
    if (self->active)
        forced = !special;
    bool closed = self->state == 1;
    s128 point;
    if (forced || closed || !head || !(head->vt->locate(head, from, &point) & 0xFF)) {
        point = (s128)entity_getHeadPosition(player);
        if (special) {
            if (player_calmsMonkeys(from)) {
                self->blocked = false;
                self->tracked = 1;
                self->delay = 5.0f;
            }
            if (self->delay > 0.0f) {
                self->delay -= game_pictureTime;
                return;
            }
            if (self->kind == 0) {
                if ((u8)consider(self, from, direction, player, point, 0, false)) {
                    lock(self);
                } else {
                    bool &blocked = self->blocked;
                    blocked |= outside(self, from, player, point, id);
                }
                return;
            }
        }
        if (forced) {
            if (memory_isInSight(self, from, direction, point, id, false, 1, false)) {
                self->target = player;
            } else {
                bool &blocked = self->blocked;
                blocked |= outside(self, from, player, point, id);
            }
            return;
        }
    }
    memory_watch(self, from, direction, player, point, id);
}
