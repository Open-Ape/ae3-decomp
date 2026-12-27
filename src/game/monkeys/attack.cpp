/*
 * The events of a monkey (event.h): what it can do from time to time, a blow, a shot, a trap, and when it does it. The body asks for one
 * that is due (monkeyBody_getEvent), and create_action.cpp makes the process for it.
 *
 * docs/game/files.tsv counts three more functions to this file. They make the process of a monkey that breathes fire, and share a
 * constant with the others of that process, so they belong to fire_breath.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/monkeys/event.h"
#include "game/monkeys/monkey.h"

using namespace simd;

namespace monkey {

static const NameText MELEE = {"melee"}, BERSERK = {"berserk"};

/* The two comparisons of the constructor. The game compares with copies of the names; the two differ only in the order in which the
 * copy is written. */
static inline Halfwords comparedWords(u128 a, u128 b)
{
    Words equal = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halfwords packed = __builtin_mips5900_ppach((Halfwords)(u128)0, (Halfwords)equal);
    return packed;
}

static inline s32 isSameHalf(u128 a, u128 b)
{
    Halfwords packed = comparedWords(a, b);
    u128 bits = (u128)packed;
    s32 result;
    u64 different = ~(u64)bits;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

static inline s32 compareAndCopy(u128 a, u128 b, u128 &copy)
{
    Halfwords packed = comparedWords(a, b);
    u128 bits = (u128)packed;
    /* matching device: the register of the original. */
    register s32 result asm("t6");
    u64 different = ~(u64)bits;
    /* matching device: the copy is written behind the comparison. */
    asm("" : "+r"(b) : "r"(packed));
    copy = b;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

static inline bool isSecondType(const EventConfig *config, Octaword &copy, const Octaword &type)
{
    /* matching device: the register of the original. */
    register u128 lo asm("t5") = type.lo;
    u128 hi = type.hi;
    s32 same = compareAndCopy(config->event_type.lo, lo, copy.lo);
    /* matching device: the second half is written behind the comparison of the first. */
    asm("" : "+r"(hi) : "r"(same));
    copy.hi = hi;
    return same && isSameHalf(config->event_type.hi, hi);
}

static inline bool isFirstType(const EventConfig *config, Octaword &copy, const Octaword &type)
{
    u128 lo = type.lo;
    u128 hi = type.hi;
    u128 packed;
    asm("pceqw %0,%1,%2\n\tppach %0,$0,%0" : "=r"(packed) : "r"(config->event_type.lo), "r"(lo));
    copy.lo = lo;
    s32 same;
    /* matching device: the first half is written before the result is turned round, the second one behind the comparison. */
    asm("" : "+r"(packed) : "m"(copy.lo));
    u64 different = ~(u64)packed;
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(different));
    asm("" : "+r"(hi) : "r"(same));
    copy.hi = hi;
    return same && isSameHalf(config->event_type.hi, hi);
}

Event::Event(const EventConfig *config, s32 occasion, s32 byRightHand)
{
    this->occasion = occasion;
    this->byRightHand = byRightHand;
    isDue = true;
    this->config = config;
    interval = 0.0f;
    u8 *sight = &needsSight;
    Octaword first, second;
    bool needs = false;
    if (stage_isSnakeGame() || isFirstType(config, first, MELEE) || isSecondType(config, second, BERSERK))
        needs = true;
    *sight = needs;
    monkeyEvent_restart(this, 0);
}

extern "C" {

const Octaword *monkeyEvent_getType(const Event *self)
{
    return &self->config->event_type;
}

const Octaword *monkeyEvent_getConfig(const Event *self)
{
    return &self->config->action_config;
}

s32 monkeyEvent_canHappen(const Event *self, u8 seesEnemy, s32 occasion)
{
    s32 can = 0;
    s32 needed = self->occasion;
    if (needed && needed != occasion)
        return can;
    if (self->byRightHand && (occasion == EVENT_WITH_NET || occasion == EVENT_WITH_CLUB))
        return can;
    if (!self->isDue)
        return can;
    if (seesEnemy) {
        can = 1;
    } else {
        if (self->needsSight)
            return can;
        /* matching device: keeps the two ways apart. */
        asm("");
        can = 1;
    }
    return can;
}

/* Only the first time it has to wait for suspension as well. */
void monkeyEvent_restart(Event *self, u8 again)
{
    f32 zero = 0.0f;
    if (self->interval >= zero) {
        const EventConfig *config = self->config;
        self->interval = randomNumber(config->interval_min, config->interval_max);
        /* matching device: the registers of the original. */
        register f32 none asm("$f2") = zero;
        register f32 wait asm("$f1") = zero;
        f32 *suspension = &self->suspension;
        u8 *isDue = (u8 *)&self->isDue;
        s32 due = 0;
        /* matching device: the address comes before the 0. */
        asm("" : "+r"(due) : "r"(suspension));
        if (!again)
            wait = self->config->suspension;
        asm("" : : "r"(suspension), "r"(isDue));
        *suspension = wait;
        if ((const u8 &)self->isDue && self->interval == none && self->suspension == none)
            due = 1;
        *isDue = due;
    }
}

static inline f32 larger(f32 a, f32 b)
{
    f32 result;
    asm("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

void monkeyEvent_passTime(Event *self, s32 mad, f32 distance)
{
    f32 interval = self->interval;
    if (!(interval < 0.0f)) {
        f32 passed = game_pictureTime;
        if (mad == 1)
            passed *= self->config->mad_accel;
        f32 suspension = self->suspension;
        self->isDue = false;
        if (suspension > 0.0f) {
            self->suspension = larger(suspension - passed, 0.0f);
            return;
        }
        const EventConfig *config = self->config;
        if (config->range_min < distance) {
            if (distance < config->range_max) {
                if (passed < interval) {
                    self->interval = larger(interval - passed, 0.0f);
                } else {
                    self->interval = 0.0f;
                    self->isDue = true;
                }
            }
        }
    }
}

}

/* The name has no letters. */
static inline bool isEmpty(const u128 &lo, const u128 &hi)
{
    /* Read as vectors: then the compiler does not move them in front of what is written before. */
    return sameNameAsm2((u128)(const Words &)lo, 0) && sameNameAsm2((u128)(const Words &)hi, 0);
}

/* Makes an event for each column that is not empty. The order decides which one happens if two are due. */
EventList::EventList(const Profile *profile)
{
    Event found[9];
    s32 i;

    count = 0;
    if (!isEmpty(profile->guard_event.lo, profile->guard_event.hi))
        found[count++] = Event(monkeyEvent_find(profile->guard_event), EVENT_THREATENED, 0);
    if (!isEmpty(profile->net_event.lo, profile->net_event.hi))
        found[count++] = Event(monkeyEvent_find(profile->net_event), EVENT_WITH_NET, 0);
    if (!isEmpty(profile->club_event.lo, profile->club_event.hi))
        found[count++] = Event(monkeyEvent_find(profile->club_event), EVENT_WITH_CLUB, 0);
    if (!isEmpty(profile->mad_event0.lo, profile->mad_event0.hi))
        found[count++] = Event(monkeyEvent_find(profile->mad_event0), EVENT_MAD, 0);
    if (!isEmpty(profile->mad_event1.lo, profile->mad_event1.hi))
        found[count++] = Event(monkeyEvent_find(profile->mad_event1), EVENT_MAD, 0);
    if (!isEmpty(profile->rhand_event.lo, profile->rhand_event.hi))
        found[count++] = Event(monkeyEvent_find(profile->rhand_event), EVENT_ALWAYS, 1);
    if (!isEmpty(profile->esc_event0.lo, profile->esc_event0.hi))
        found[count++] = Event(monkeyEvent_find(profile->esc_event0), EVENT_ALWAYS, 0);
    if (!isEmpty(profile->esc_event1.lo, profile->esc_event1.hi))
        found[count++] = Event(monkeyEvent_find(profile->esc_event1), EVENT_ALWAYS, 0);
    if (!isEmpty(profile->esc_event2.lo, profile->esc_event2.hi))
        found[count++] = Event(monkeyEvent_find(profile->esc_event2), EVENT_ALWAYS, 0);
    Event *list = new Event[count];
    events = list;
    s32 n = count;
    for (i = 0; i < n; i++)
        list[i] = found[i];
}

EventList::~EventList()
{
    delete[] events;
}

extern "C" {

void monkeyEvents_restart(EventList *self)
{
    for (s32 i = 0; i < self->count; i++)
        monkeyEvent_restart(&self->events[i], 1);
}

s32 monkeyEvents_getCount(const EventList *self)
{
    return self->count;
}

Event *monkeyEvents_get(EventList *self, s32 number)
{
    return &self->events[number];
}

/* Returns 0 and is not used; probably the rest of a function for the list of attacks. */
/* Nobody calls it. */
s32 monkeyEvents_returnZero()
{
    return 0;
}

Event *monkeyEvents_find(EventList *self, u8 seesEnemy, s32 occasion)
{
    for (s32 i = 0; i < self->count; i++) {
        if (monkeyEvent_canHappen(&self->events[i], seesEnemy, occasion))
            return &self->events[i];
    }
    return 0;
}

/* When the player dies, nothing is due any more. */
void monkeyEvents_update(EventList *self, u128 place, u128 enemy, s32 mad)
{
    if (player_isAlive()) {
        Vector delta = sub((Vector)enemy, (Vector)place);
        f32 distance = __builtin_sqrtf(getX(dot(delta, delta)));
        for (s32 i = 0; i < self->count; i++)
            monkeyEvent_passTime(&self->events[i], mad, distance);
    } else {
        for (s32 i = 0; i < self->count; i++) {
            Event *event = &self->events[i];
            event->interval = -1.0f;
            event->isDue = false;
        }
    }
}

}

}
