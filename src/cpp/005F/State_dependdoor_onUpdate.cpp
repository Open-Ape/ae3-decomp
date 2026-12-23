#include "m2c_ee_packed.h"

/* Nonzero when both quadwords are equal. */
static inline s32 equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw((s128)a, (s128)b));
    u64 low = packed;
    s32 result;
    /* matching device: nor and sltiu reduce the packed mask to 0 or 1. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(low));
    return result;
}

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
        s32 none = equal(lo.bits, 0) && equal(hi.bits, 0);
        return none ^ 1;
    }
};

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Item { void *vt; bool on; };
struct Registry { Item *(**vt)(Registry *, s128); };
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
Registry *entities_find_0020B150(void *);
void func_003622A8(s32, s32);
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32);
s32 func_0037052C(s32);
void Timer_advance(f32 *, f32);
f32 Timer_clamp(f32 *, f32, f32);
/* matching device: the matched definition returns a Name by value. The result pointer is explicit here. */
void func_0037BDC8(Name *, const char *, const char *);
void func_0037C0D8(const char *);
extern s128 D_0071B200;
extern const char D_0071B490[], D_0071B4A8[], D_0071B4C0[];
}

static inline u8 switched(State_dependdoor *self)
{
    u8 state;
    Registry *r = entities_find_0020B150(self->actor->link);
    if (r) {
        Item *item = r->vt[2](r, D_0071B200);
        if (item) {
            /* matching device: keeps this arm separate from the two zero arms. */
            __asm__ volatile("");
            state = item->on;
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
    if ((u8)func_0037052C(self->sound))
        func_003622A8(self->sound, 0);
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
        self->sound = func_0036252C(actor->name(on), position, 64, 64, 0, 0, 0, 1.0f);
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
        func_0037C0D8(self->actor->model);
        Name found;
        if (on)
            func_0037BDC8(&found, D_0071B4A8, D_0071B4C0);
        else
            func_0037BDC8(&found, D_0071B490, D_0071B4C0);
        key.take(found);
        if (key.valid()) {
            stopSound(self);
            if (self->count > 10)
                self->sound = func_0036252C(&key, self->actor->position, 64, 64, 0, 0, 0, 1.0f);
        }
        self->done = true;
    }
    self->last = on;
}
