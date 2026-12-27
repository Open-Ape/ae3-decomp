#ifndef GAME_TEXT_STAGE_TEXT_H
#define GAME_TEXT_STAGE_TEXT_H

/*
 * The texts of a stage, and a stack of states (src/game/text/stage_text.cpp and test_states.cpp).
 *
 * The two subjects have nothing to do with each other. The stack of states is a small tool: a class with steps, such as the
 * player of the music or the pages of the sound monitor, keeps one and asks for the current state in its update.
 */

#include "game/text/library.h"

extern "C" {
/* Adds the texts of a stage under the name "area". "name" is that of the stage. */
void stageText_load(const char *name);
void stageText_remove();
}

/* A step of a class. The numbers of the callers begin with 2; StateStack_currentName calls that one STATE_0. */
enum { STATE_FIRST = 2 };

struct State {
    s32 number;                     /* 0x00 */
    s32 count;                      /* 0x04: how often State_step was called since the state began */

    static void *operator new(u32 size) { return _Znwj(size); }
    static void operator delete(void *memory) { _ZdlPv(memory); }
    State();
};

/* std::deque<State *>: its memory comes in pieces (nodes), and a map lists them. */
struct StatePlace {
    enum { NODE_LENGTH = 128 };     /* states in a node; 512 bytes */

    State **current;                /* 0x00 */
    State **first, **last;          /* 0x04: of the node */
    State ***node;                  /* 0x0C: the place in the map */
};

struct StateDeque {
    State ***map;                   /* 0x00 */
    u32 mapSize;                    /* 0x04 */
    StatePlace start;               /* 0x08 */
    StatePlace finish;              /* 0x18: behind the last state */
};                                  /* 0x28 */

/* Only the last state counts. No caller has more than one state on its stack. */
struct StateStack {
    StateDeque *states;
};

extern "C" {
void State_set(State *, s32 number);
void State_construct_base(State *);
void State_construct(State *);
void State_count(State *);
/* Counts, and returns the number for the switch of the caller. */
s32 State_step(State *);

void StateStack_construct_base(StateStack *);
void StateStack_construct(StateStack *);
void StateStack_destruct_base(StateStack *);
void StateStack_destruct(StateStack *);
void StateStack_push(StateStack *, s32 number);
/* The second parameter is not used. */
void StateStack_pop(StateStack *, s32);
State *StateStack_current(StateStack *);
const char *StateStack_currentName(StateStack *);

StatePlace *StatePlace_decrement(StatePlace *);

/* std::reverse for the letters of a string. The third parameter is a type for the library, without data. */
void reverseLetters(char *first, char *last, s32);
}

inline State::State() { State_construct(this); }

#endif
