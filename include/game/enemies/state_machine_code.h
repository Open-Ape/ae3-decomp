#ifndef GAME_ENEMIES_STATE_MACHINE_CODE_H
#define GAME_ENEMIES_STATE_MACHINE_CODE_H

/*
 * The code that all state machines share. Each has a source of its own (<enemy>_machine.cpp), as in the game: Machine::enter, Machine::dispatch,
 * and one small function for each event.
 */
#include "game/enemies/state_machine.h"

namespace enemy {

/* Goes to the state next; 0 stays in the present one. While next is a state that only chooses, it is asked for the state that follows.
 * The tracer may forbid the change; the ones in the game never do. Returns whether the machine is in a new state. */
template <class Machine, class State, class Process>
static inline bool enterState(Machine *machine, State *next, Process *)
{
    while (next != 0) {
        if (next->isChoice()) {
            next = next->choose(machine, machine->process);
            continue;
        }
        s32 from = machine->state->getId();
        bool allowed = machine->tracer->mayEnter(machine, from, next->getId());
        if (allowed) {
            Process *process = machine->process;
            machine->state = next;
            next->enter(machine, process);
        } else {
            next = 0;
        }
        machine->tracer->entered(machine, from, machine->state->getId(), allowed);
        break;
    }
    return next != 0;
}

} // namespace enemy

/*
 * Machine::dispatch: calls the function for an event, then the method that the transition left behind (none does in these enemies). Returns
 * whether the state knew the event. handlers is the table of the functions in the order of enum Event.
 */
#define ENEMY_DISPATCH                                                                                                \
    bool Machine::dispatch(s32 event)                                                                                 \
    {                                                                                                                 \
        bool handled = false;                                                                                          \
        s32 before = state->getId();                                                                                  \
        bool allowed = tracer->mayDispatch(this, before, event);                                                       \
        After after = 0;                                                                                              \
        if (allowed)                                                                                                  \
            handled = (this->*handlers[event])(&after);                                                               \
        if (after)                                                                                                    \
            (getProcess()->*after)(this);                                                                             \
        tracer->dispatched(this, before, event, allowed, handled);                                                    \
        return handled;                                                                                               \
    }

/* The function of a machine for one event: asks the present state for the next one and enters it. */
#define ENEMY_EVENT(event)                                                                                            \
    static inline State *event##Of(State *state, Machine *machine, Process *process, bool *handled, After *after)     \
    {                                                                                                                 \
        return state->event(machine, process, handled, after);                                                        \
    }                                                                                                                 \
    bool Machine::event(After *after)                                                                                 \
    {                                                                                                                 \
        bool handled = true;                                                                                          \
        enter(event##Of(state, this, process, &handled, after));                                                      \
        return handled;                                                                                               \
    }

/* The tracer that a machine has when nobody gave it one. */
#define ENEMY_SET_TRACER                                                                                              \
    void Machine::setTracer(Tracer *newTracer)                                                                        \
    {                                                                                                                 \
        static Tracer nobody;                                                                                         \
        if (newTracer == 0)                                                                                           \
            newTracer = &nobody;                                                                                      \
        tracer = newTracer;                                                                                           \
    }

/* The same as an inline function, for the three machines that need it only once, in the constructor below.
 * matching device: written with ?: here. */
#define ENEMY_SET_TRACER_INLINE                                                                                       \
    inline void Machine::setTracer(Tracer *newTracer)                                                                 \
    {                                                                                                                 \
        static Tracer nobody;                                                                                         \
        tracer = newTracer ? newTracer : &nobody;                                                                     \
    }

/*
 * The functions of a LogTracer. eventNames and stateNames are the original names, in the order of enum Event and enum StateId. A state of 0 stands
 * for the present one.
 */
#define ENEMY_LOG(LogTracer, eventNames, stateNames)                                                                  \
    static inline const char *LogTracer##_nameOf(Machine *machine, s32 state)                                         \
    {                                                                                                                 \
        if (state == 0)                                                                                               \
            state = machine->state->getId();                                                                          \
        return stateNames[state];                                                                                     \
    }                                                                                                                 \
    void LogTracer::entered(Machine *machine, s32 from, s32 to, bool done)                                            \
    {                                                                                                                 \
        const char *next = LogTracer##_nameOf(machine, to);                                                           \
        const char *before = LogTracer##_nameOf(machine, from);                                                       \
        enemyLog_transition(depth, machine->process->getName(), before, next, done);                                  \
    }                                                                                                                 \
    bool LogTracer::mayDispatch(Machine *machine, s32 state, s32 event)                                               \
    {                                                                                                                 \
        const char *name = eventNames[event];                                                                         \
        const char *present = LogTracer##_nameOf(machine, state);                                                     \
        enemyLog_beginEvent(depth, machine->process->getName(), present, name);                                       \
        return true;                                                                                                  \
    }                                                                                                                 \
    void LogTracer::dispatched(Machine *machine, s32 state, s32 event, bool allowed, bool handled)                    \
    {                                                                                                                 \
        const char *name = eventNames[event];                                                                         \
        const char *present = LogTracer##_nameOf(machine, state);                                                     \
        enemyLog_endEvent(depth, machine->process->getName(), present, name, allowed, handled);                       \
    }

#endif
