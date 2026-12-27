/* matching device: -mvu0-use-vf1-vf31 for the offset from the tracked object. */
#include "common.h"
#include "name_compare.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the handle lookup, model access and four-byte array stride. */
struct Name {
    s128 lo, hi;
};
struct Value;
typedef Value *Item;
struct Handle { Entity *ptr; s32 generation; };
struct Body { u8 pad[0x40]; s128 position; };
struct Actor {
    u8 pad[0x14];
    Body *body;
    u8 pad18[0xBC - 0x18];
    f32 time;
    u8 padC0[0x10];
    Name key;
    bool keyEmpty() const { return emptyName(key.lo) && emptyName(key.hi); }
    u8 padF0[0x40];
    Name sound;
    s32 state;
    Item *items;
    s32 count;
    u8 pad15C[0x1F4 - 0x15C];
    f32 delay;
    u8 pad1F8[0x270 - 0x1F8];
    s32 track, channel;
};
struct Callback;
struct Context;
struct Vtable {
    u8 pad[0x18];
    s32 (*notify)(Callback *, Context *, void *);
    u8 pad1C[0x40 - 0x1C];
    s32 (*step)(Callback *, Callback **);
};
struct Callback { Vtable *vt; };
struct Context { void *data; Callback *listener; };
struct Self {
    u8 pad[4];
    bool pending;
    u8 pad05[3];
    Actor *actor;
    u8 pad0C[0x4F8 - 0xC];
    Callback *action;
    u8 pad4FC[0x570 - 0x4FC];
    Vec offset;
    u8 pad580[0x1C];
    bool flag, active;
    u8 pad59E[0x630 - 0x59E];
    u8 tracker[0x28];
    Handle source;
    u8 pad660[0x80];
    bool reset;
};
struct Matrix { s128 rows[4]; };
extern "C" {
extern s128 D_006CE780; /* "enemy" */
extern u8 preference_enemy_debug, preference_hideAll;
extern f32 game_pictureTime;
void GenieWatcher_update(void *, const s128 *);
Entity *entities_find(const Name *);
void *EntityHandle_assign(Handle *, Entity *);
s32 EntityHandle_isValid(Handle *);
Entity *EntityHandle_get(Handle *);
void GroundBehavior_updateComponents(Self *);
Matrix *Puppet_getMatrix(Body *);
s32 enemyEffect_updateMatrix(void *, Matrix *);
s32 enemySound_playAt(s32 *, Name *, s128 *, f32);

/* Runs the genie watcher, state logic, components and timers each update, looking up a named leader on the first
 * update if configured. */
s32 GroundBehavior_update(Self *self, Context *ctx)
{
    self->reset = false;
    s128 position = self->actor->body->position;
    GenieWatcher_update(self->tracker, &position);
    if (self->pending) {
        Actor *actor = self->actor;
        Name *key = &actor->key;
        if (!actor->keyEmpty()) {
            Handle *source = &self->source;
            EntityHandle_assign(source, entities_find(key));
            if (EntityHandle_isValid(source)) {
                s128 pos = self->actor->body->position;
                Vec origin = EntityHandle_get(source)->position;
                Item *existing = self->actor->items;
                self->offset = __builtin_mips5900_vsub(15, (Vec)pos, origin, origin);
                if (!existing) {
                    Entity *entity = EntityHandle_get(source);
                    EnemyPart *enemy = (EnemyPart *)entity->query(D_006CE780);
                    Item *items = (Item *)enemy->members(&self->actor->count);
                    Actor *owner = self->actor;
                    owner->items = new Item[owner->count];
                    for (s32 i = 0; i < self->actor->count; ++i)
                        self->actor->items[i] = items[i];
                }
            }
        }
    }
    bool flag = false;
    if (preference_enemy_debug)
        flag = !preference_hideAll;
    self->flag = flag;
    self->active = true;
    self->action->vt->step(self->action, &self->action);
    ctx->listener->vt->notify(ctx->listener, ctx, ctx->data);
    GroundBehavior_updateComponents(self);
    enemyEffect_updateMatrix(&self->actor->track, Puppet_getMatrix(self->actor->body));
    Actor *actor = self->actor;
    if (actor->delay != 0.0f) {
        actor->delay -= game_pictureTime;
        if (actor->delay < 0.0f) {
            Matrix *matrix = Puppet_getMatrix(actor->body);
            enemySound_playAt(&self->actor->channel, &self->actor->sound, &matrix->rows[3], 1.0f);
            self->actor->delay = 0.0f;
        }
    }
    self->actor->time -= game_pictureTime;
    self->pending = false;
    return 0;
}
}
