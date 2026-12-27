#ifndef GAME_MONKEYS_EVENT_H
#define GAME_MONKEYS_EVENT_H

#include "game/monkeys/model.h"
#include "game/monkeys/world.h"

namespace monkey {

/* What has to be the case before an event can happen. */
enum EventOccasion {
    EVENT_ALWAYS = 0,           /* esc_event0 to 2, rhand_event */
    EVENT_MAD = 1,              /* mad_event0 and 1: the monkey is mad */
    EVENT_WITH_NET = 2,         /* net_event: it has the net of the player */
    EVENT_WITH_CLUB = 3,        /* club_event: it has the club */
    EVENT_THREATENED = 4        /* guard_event: the player strikes at it */
};

/*
 * Something that a monkey can do from time to time: a blow, a shot, a trap. A row of monkeyevent.exdb says what and how often
 * (EventConfig in profile.h). It is due when the time interval has gone by, a random one between interval_min and interval_max. The time
 * only passes while the enemy is between range_min and range_max away; before the first time suspension passes as well.
 */
struct Event {
    const EventConfig *config;  /* 0x00 */
    u8 needsSight;              /* 0x04: 1: only when the monkey sees its enemy: blows, and everything in the stages of Mesal Gear */
    s32 occasion;               /* 0x08: EventOccasion */
    u8 byRightHand;             /* 0x0C: 1: rhand_event: not while a gadget of the player is in this hand */
    f32 interval;               /* 0x10: seconds until it is due; below 0: never */
    f32 suspension;             /* 0x14 */
    bool isDue;                 /* 0x18: it can happen now */

    Event() {}
    Event(const EventConfig *config, s32 occasion, s32 byRightHand);
};                              /* 0x1C */

/* The events in the row of a monkey, at most nine. */
struct EventList {
    Event *events;
    s32 count;

    EventList(const Profile *profile);
    ~EventList();
};

extern "C" {
/* It is due and nothing speaks against it. */
s32 monkeyEvent_canHappen(const Event *self, u8 seesEnemy, s32 occasion);
/* One frame. distance: how far away the enemy is. mad: 1: the time goes mad_accel times as fast. */
void monkeyEvent_passTime(Event *self, s32 mad, f32 distance);

/* All events get a new time, as if each had just happened. */
void monkeyEvents_restart(EventList *self);
s32 monkeyEvents_getCount(const EventList *self);
Event *monkeyEvents_get(EventList *self, s32 number);
/* The first event that can happen now, 0 for none. The order is that of the constructor: guard, gadget, mad, right hand, the others. */
Event *monkeyEvents_find(EventList *self, u8 seesEnemy, s32 occasion);
/* One frame, with the places of the monkey and of its enemy. */
void monkeyEvents_update(EventList *self, u128 place, u128 enemy, s32 mad);
}

}

#endif
