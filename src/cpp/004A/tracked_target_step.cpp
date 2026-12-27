#include "common.h"
#include "name_compare.h"

/* Layout inferred from the step handlers, name checks and tracked positions. */
/* 32 characters, copied and compared as two quadwords. */
struct Name {
    union {
        char text[32];
        struct { s128 lo, hi; };
    };
    Name() {}
    Name(const Name &n) : lo(n.lo), hi(n.hi) {}
    Name &operator=(const Name &n)
    {
        lo = n.lo;
        hi = n.hi;
        return *this;
    }
};
struct Header {
    u8 pad[0x20];
    Name name;
    bool matches(const Name &n) const { return sameName(name.lo, n.lo) && sameName(name.hi, n.hi); }
};
struct Part;
struct Methods {
    u8 pad[8];
    Part *(*find)(Part *, s128);
    u8 pad0C[0x30];
    s32 (*state)(Part *);
};
struct Part {
    Methods *vt;
    u8 pad04[0x2C];
    s128 position;
    u8 pad40[12];
    u32 mode;
    bool valid() const { return mode < 2; }
};
struct Handle { Part *ptr; s32 generation; };
struct Actor {
    u8 pad[0x10];
    Header *header;
    u8 pad14[0x40 - 0x14];
    void *target;
    u8 pad44[0x30];
    u8 step[0xD0 - 0x74];
    Name key;
    u8 padF0[0x60];
    s32 mode;
    u8 pad154[0x14];
    Handle track;
    bool keyEmpty() const { return emptyName(key.lo) && emptyName(key.hi); }
};
struct Action {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x10];
    s32 state;
    u8 pad20[0x658 - 0x20];
    Handle source;
    void set(s32 n) { if (state != 1) state = n; }
};
struct Self { void *vt; Action *action; };

extern "C" {
extern const Name D_006CEF10, D_006CEF30;
extern const s128 D_006CE780; /* "enemy" */
s32 EntityHandle_isValid(Handle *);
Part *EntityHandle_get(Handle *);
s32 enemy_idle_Machine_dispatch(void *, s32);
s32 zak_gnd_Machine_dispatch(void *, s32);
s32 enemyPoints_findContainingTriangle(void *, s128 *);

/* While waiting in ambush, may change idle behavior based on the march leader or target area, or request a jump for
 * other profiles. */
s32 enemy_Idle_updateAmbush(Self *self, void *ctx)
{
    s128 first, second;
    Name name = D_006CEF10;
    Action *action = self->action;
    Header *header = action->actor->header;
    name = D_006CEF30;
    if (header->matches(name)) {
        if (EntityHandle_isValid(&action->source)) {
            if (EntityHandle_get(&self->action->source)->valid()) {
                Part *part = EntityHandle_get(&self->action->source);
                Part *child = part->vt->find(part, D_006CE780);
                if (child->vt->state(child) != 1) {
                    self->action->set(2);
                    enemy_idle_Machine_dispatch(ctx, 1);
                    zak_gnd_Machine_dispatch(self->action->actor->step, 11);
                }
            }
        } else if (!self->action->actor->keyEmpty()) {
            self->action->set(0);
            enemy_idle_Machine_dispatch(ctx, 1);
            zak_gnd_Machine_dispatch(self->action->actor->step, 11);
        }
        if (self->action->actor->target) {
            first = EntityHandle_get(&self->action->actor->track)->position;
            if (enemyPoints_findContainingTriangle(self->action->actor->target, &first)) {
                self->action->set(2);
                enemy_idle_Machine_dispatch(ctx, 1);
                zak_gnd_Machine_dispatch(self->action->actor->step, 11);
                self->action->actor->mode = 2;
            }
        }
    } else if (action->actor->target) {
        second = EntityHandle_get(&action->actor->track)->position;
        if (enemyPoints_findContainingTriangle(self->action->actor->target, &second))
            enemy_idle_Machine_dispatch(ctx, 2);
    }
    return 0;
}
}
