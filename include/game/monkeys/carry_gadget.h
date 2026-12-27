#ifndef GAME_MONKEYS_CARRY_GADGET_H
#define GAME_MONKEYS_CARRY_GADGET_H

#include "dropped_gadget.h"
#include "game/monkeys/model.h"
#include "game/monkeys/world.h"

namespace monkey {

/*
 * The net or the club of the player as an object in the hand of a monkey (Body::gadget; 0x10 bytes). kind is DROPPED_NET or
 * DROPPED_CLUB. Its other functions are in steal_gadget.cpp.
 */
struct Gadget {
    s32 kind;                   /* 0x00 */
    void *model, *unknown_08, *unknown_0C;

    Gadget(s32 kind);
};

/* The monkeys of a stage: their numbers in monkeyprofile.exdb. */
struct MonkeyList;
extern "C" void StageMonkeyList_construct(MonkeyList *self, s32 number) throw();        /* its constructor */
struct MonkeyList {
    struct Entry {
        s32 index;
        s32 unknown_04;
    } *entries;
    s32 count;

    MonkeyList(s32 number) { StageMonkeyList_construct(this, number); }
    ~MonkeyList() { delete[] entries; }
};

/* A pointer to such a list; carry_gadget.cpp has the one of the present stage. */
struct StageMonkeys {
    MonkeyList *list;

    StageMonkeys() : list(0) {}
    void set(MonkeyList *next) { list = next; }
    void clear()
    {
        MonkeyList *old = list;
        delete old;
        list = 0;
    }
    bool isFree(s32 index) const;
};

extern "C" {
/* For the start and the end of a stage. */
void stageMonkeys_load();
void stageMonkeys_free();

/* Called in each frame: what is known about the two gadgets on the ground is asked for again. */
void droppedGadgets_forget();
/* Called in each frame: in the first two seconds of a stage no monkey takes a gadget. */
void droppedGadgets_countDown();
/* DROPPED_NET, DROPPED_CLUB or DROPPED_NOTHING. */
s32 droppedGadget_getKind();
/* Where it lies on the mesh of the monkeys; the origin if there is none. */
simd::Vector droppedGadget_getLandingPlace();

/* The monkey with this number takes the gadget that lies there; 0 if there is none. */
Gadget *droppedGadget_pickUp(s32 monkey);
/* Throws it away again: it flies from one place to another and lies there. */
void MonkeyGadget_throwAway(Gadget *self, u128 from, u128 to);
/* The gadget that a monkey had when the player left the stage: it still has it when they come back. 0 for none. */
Gadget *MonkeyGadget_create(s32 monkey);
}

}

#endif
