#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "game/entity/parts.h"

/* A name is two quadwords. */
/* matching device: the words view keeps these copies apart from the s128 stores. */
union Half { s128 bits; m2c_ee_v4si words; };
struct Name {
    Half lo, hi;
    void clear() { lo.words = (m2c_ee_v4si)(s128)0; hi.words = (m2c_ee_v4si)(s128)0; }
    void take(Name &from)
    {
        s128 zero = 0;
        lo.words = from.lo.words;
        from.lo.bits = zero;
        hi.words = from.hi.words;
        /* matching device: keeps the last store after the copy. */
        __asm__ volatile("");
        from.hi.bits = zero;
    }
    bool valid() const
    {
        /* matching device: keeps the stores above ahead of the test. */
        __asm__ volatile("");
        s32 none = emptyName(lo.bits) && emptyName(hi.bits);
        return none ^ 1;
    }
};

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Actor {
    u8 pad0[0x10];
    char model[0x20];
    s128 position;
    u8 pad40[0x140];
    u8 link[0x48];
    f32 step;
    u8 pad1CC[0x2F0 - 0x1CC];
    Name onSound, offSound;
    u8 pad330[0x650 - 0x330];
    f32 value;
    u8 pad654[0xBC];
    f32 limit;
    const Name *name(u8 on) const { return on ? &onSound : &offSound; }
};
struct State_dependdoor {
    u8 pad0[0x14];
    Actor *actor;
    u8 pad18[0x28];
    bool done;
    u8 last;
    s32 sound, count;
};

extern "C" {
Entity *entities_findByName(void *);
void sound_stop(s32, s32);
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32);
s32 SHandle_isAlive(s32);
void Timer_advance(f32 *, f32);
f32 Timer_clamp(f32 *, f32, f32);
/* matching device: the matched definition returns a Name by value. The result pointer is explicit here. */
void luaParam_getName(Name *, const char *, const char *);
void luaParam_setNamespace(const char *);
extern s128 D_0071B200; /* "Trigger" */
extern const char D_0071B490[], D_0071B4A8[], D_0071B4C0[];
}

static inline u8 switched(State_dependdoor *self)
{
    u8 state;
    Entity *r = entities_findByName(self->actor->link);
    if (r) {
        TriggerPart *trigger = (TriggerPart *)r->query(D_0071B200);
        if (trigger) {
            /* matching device: keeps this arm separate from the two zero arms. */
            __asm__ volatile("");
            state = trigger->on;
        } else {
            state = 0;
        }
    } else {
        state = 0;
    }
    return state;
}
static inline void stopSound(State_dependdoor *self)
{
    if ((u8)SHandle_isAlive(self->sound))
        sound_stop(self->sound, 0);
}

/* Plays the on or off sound when the switch changes, moves the value towards its limit or zero, and plays the
 * end sound once when it gets there. */
extern "C" void State_dependdoor_onUpdate(State_dependdoor *self)
{
    self->count++;
    u8 on = switched(self);
    if (self->last != on) {
        self->done = false;
        stopSound(self);
        Actor *actor = self->actor;
        /* matching device: the position is read before the sound name is chosen. */
        s128 position = actor->position;
        self->sound = sound_playAt(actor->name(on), position, 64, 64, 0, 0, 0, 1.0f);
    }
    Actor *actor = self->actor;
    if (on)
        Timer_advance(&actor->value, actor->step);
    else
        Timer_advance(&actor->value, -actor->step);
    f32 value = Timer_clamp(&self->actor->value, 0.0f, self->actor->limit);
    if (!self->done && (value == self->actor->limit || value == 0.0f)) {
        Name key;
        key.clear();
        luaParam_setNamespace(self->actor->model);
        Name found;
        if (on)
            luaParam_getName(&found, D_0071B4A8, D_0071B4C0);
        else
            luaParam_getName(&found, D_0071B490, D_0071B4C0);
        key.take(found);
        if (key.valid()) {
            stopSound(self);
            if (self->count > 10)
                self->sound = sound_playAt(&key, self->actor->position, 64, 64, 0, 0, 0, 1.0f);
        }
        self->done = true;
    }
    self->last = on;
}
