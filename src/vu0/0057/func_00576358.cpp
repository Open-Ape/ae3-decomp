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
extern u8 D_006354E0, D_006354E7;
extern f32 D_00635488;
extern s128 D_00708250, D_007082B0;
Player *func_00221644();
s32 func_00316448(void);
Vec func_0031636C(Player *);
s32 func_0031645C(s128);
void func_005760C0(Aim *, s128, s128, void *, s128, s32);
f32 func_004748AC(Vec, Vec);
s32 func_00575FC0(Aim *, s128, s128, s128, s32, bool, u8, bool);
void func_00576A70(Aim *, s128, void *, s128);
}

static inline f32 distance2(s128 a, s128 b)
{
    Vec d = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)b);
    return func_004748AC(d, d);
}

static inline bool assist()
{
    return D_006354E7 && !D_006354E0;
}

/* Tests the point against the aim and records the target when it is hit. */
static inline s32 consider(Aim *self, s128 from, s128 direction, void *target, s128 point, s32 id, bool full)
{
    f32 distance = distance2(point, from);
    f32 reach = self->config->reach;
    s32 hit = distance < reach * reach;
    if (!hit)
        hit = func_00575FC0(self, from, direction, point, id, full, 0, assist());
    if (hit)
        func_00576A70(self, from, target, point);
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
    func_00576A70(self, from, target, point);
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

extern "C" void func_00576358(Aim *self, s128 from, s128 direction)
{
    Player *player = func_00221644();
    Part *body = player->vt->find(player, D_00708250);
    Part *head = player->vt->find(player, D_007082B0);
    s32 id = body->vt->id(body);
    s32 special = func_00316448();
    bool forced = false;
    if (self->active)
        forced = !special;
    bool closed = self->state == 1;
    s128 point;
    if (forced || closed || !head || !(head->vt->locate(head, from, &point) & 0xFF)) {
        point = (s128)func_0031636C(player);
        if (special) {
            if (func_0031645C(from)) {
                self->blocked = false;
                self->tracked = 1;
                self->delay = 5.0f;
            }
            if (self->delay > 0.0f) {
                self->delay -= D_00635488;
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
            if (func_00575FC0(self, from, direction, point, id, false, 1, false)) {
                self->target = player;
            } else {
                bool &blocked = self->blocked;
                blocked |= outside(self, from, player, point, id);
            }
            return;
        }
    }
    func_005760C0(self, from, direction, player, point, id);
}
