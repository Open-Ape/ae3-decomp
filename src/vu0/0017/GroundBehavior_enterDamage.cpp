/* matching device: -mvu0-use-vf1-vf31 for the height adjustment. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the step handlers, height calculation and message dispatch. */
struct Name { s128 lo, hi; };
/* matching device: the serial field and the serial counter are both volatile. Two volatile accesses always
   depend on each other, which keeps the field store behind the counter store. */
struct Message { s128 bits, other; f32 amount; s128 name; volatile u64 serial; };
struct Part;
struct Methods {
    u8 pad[8];
    s32 (*status)(Part *);
    u8 pad0C[12];
    s32 (*send)(Part *, s32, s32, Message *);
};
struct Part {
    Methods *vt;
    u8 pad04[0x48];
    u32 mode;
    bool valid() const { return mode < 2; }
};
struct Handle { Part *ptr; s32 generation; };
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 count;
    void *get(s32 i) const { return i < count ? entries[i] : 0; }
};
struct Body {
    u8 pad[0x10];
    void *state;
    u8 pad14[0x2C];
    s128 position;
};
struct Actor {
    void *vt;
    s32 id;
    u8 pad08[12];
    Body *body;
    Table *table;
    u8 pad1C[0x88 - 0x1C];
    f32 height;
    u8 pad8C[8];
    s32 counter;
    u8 pad98[4];
    f32 x, y, z, delay;
    u8 padAC[10];
    bool adjust;
    u8 padB7[0x150 - 0xB7];
    s32 mode;
    u8 pad154[12];
    Handle source;
    u8 pad168[0x200 - 0x168];
    s128 transform[4];
};
struct State {
    void *vt;
    Body *body;
    u8 data[0x18];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};
struct Handler { const void *vt; };
struct Motion { void *vt; Body *body; };
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x10];
    s32 state;
    State current;
    u8 pad4C[0x180 - 0x4C];
    Motion motion;
    u8 pad188[0x42C - 0x188];
    Handler *handler;
    u8 pad430[0x4BC - 0x430];
    u8 primary[0xC], next[0x28];
    Part *test;
    u8 pad4F4[4];
    u8 steps[0x48];
    void *extra;
    u8 pad544[0x650 - 0x544];
    bool active;
    u8 pad651[0x664 - 0x651];
    u8 sequence[4];
};
extern "C" {
extern const Name D_006CE8E0;
extern volatile u64 D_006A2F28;
extern s8 D_00732160;
extern Handler D_00732168;
extern const void *GroundContinuation_ApproachOrAttackAfterDamageSpin_vtable;
s32 enemy_ActionMachine_dispatch(void *, s32);
s32 enemy_idle_Machine_dispatch(void *, s32);
s128 simd_Vector_make(f32, f32, f32, f32);
s128 GroundBehavior_probeGround(Self *, Vec *, f32);
f32 simd_getY(Vec);
void GroundBehavior_getScaledDamageParameters(Self *, f32 *, f32 *, f32 *);
s32 EntityHandle_isValid(Handle *);
Part *EntityHandle_get(Handle *);
s32 enemyEffect_playWithMatrix(void *, const Name *, void *, s32);
s32 GroundBehavior_requestFatalHitAnimation(Self *, void *, s32);
void enemy_Flash_begin(Motion *, f32);
s32 GroundBehavior_prepareDamageKnockback(Self *, void *);

/* Selects a fatal hit reaction, a flash with an optional counterattack, or ordinary knockback according to health,
 * flags and available motions. */
s32 GroundBehavior_enterDamage(Self *self, void *ctx)
{
    struct { Message msg; Name key; Vec diff; } frame;
    void *task = ctx;
    /* matching device: preserve the task before testing the extra step. */
    asm("" : "+r"(task));
    if (self->extra)
        enemy_ActionMachine_dispatch(&self->extra, 1);
    if (self->state != 1)
        self->state = 0;
    enemy_idle_Machine_dispatch(self->primary, 1);
    Actor *actor = self->actor;
    actor->mode = 0;
    if (actor->adjust) {
        s128 pos = actor->body->position;
        s128 shift = simd_Vector_make(0.0f, actor->height, 0.0f, 0.0f);
        frame.diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
        s128 moved = GroundBehavior_probeGround(self, &frame.diff, 100.0f);
        Vec result = __builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
        Vec delta = __builtin_mips5900_vsub(15, (Vec)pos, result, (Vec)pos);
        actor->height += simd_getY(delta);
    }
    Actor *motion = self->actor;
    GroundBehavior_getScaledDamageParameters(self, &motion->x, &motion->y, &motion->z);
    Actor *current = self->actor;
    current->counter = 0;
    if (current->delay <= 0.0f) {
        if (EntityHandle_isValid(&current->source) && EntityHandle_get(&self->actor->source)->valid()) {
            Part *part = EntityHandle_get(&self->actor->source);
            s32 (*send)(Part *, s32, s32, Message *) = part->vt->send;
            s32 id = self->actor->id;
            u64 serial = D_006A2F28++;
            frame.msg.bits = 0;
            frame.msg.other = 0;
            frame.msg.amount = 10.0f;
            frame.msg.name = 0;
            frame.msg.serial = serial;
            send(part, id, 0, &frame.msg);
        }
        frame.key = D_006CE8E0;
        enemyEffect_playWithMatrix(self->sequence, &frame.key, &self->actor->transform, 3);
        return GroundBehavior_requestFatalHitAnimation(self, task, 0);
    }
    if (self->active && current->table->get(27)) {
        if (!D_00732160) {
            D_00732168.vt = &GroundContinuation_ApproachOrAttackAfterDamageSpin_vtable;
            D_00732160 = 1;
        }
        enemy_ActionMachine_dispatch(self->steps, 1);
        self->motion.body = self->actor->body;
        enemy_Flash_begin(&self->motion, 0.75f);
        enemy_ActionMachine_dispatch(self->steps, 3);
        /* matching device: fetch the method and receiver separately. */
        Part *test = *(Part *volatile *)&self->test;
        if (test->vt->status(self->test) != 1) {
            Actor *a = self->actor;
            Table *table = a->table;
            a->body->state = self->current.data;
            self->current.body = a->body;
            State *state = &self->current;
            state->item = table->get(27);
            state->timer = 0;
            state->flag = false;
            state->active = true;
            self->handler = &D_00732168;
            enemy_ActionMachine_dispatch(self->next, 3);
        }
        return 0;
    }
    return GroundBehavior_prepareDamageKnockback(self, task);
}
}
