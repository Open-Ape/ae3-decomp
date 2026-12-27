/*
 * The state machine of what an enemy on foot does while it has not noticed the player (gnd_idle.h). The state Change is entered first and by
 * every event change: it asks the process for the kind and goes on to the state for it.
 */
#include "game/enemies/gnd_idle.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace idle {

struct Wander;
struct Stop;
struct Patrol;
struct Ambush;
struct Watch;
struct Special;

struct Change : State {
    virtual s32 getId() { return STATE_CHANGE; }
    virtual s32 update(Machine *machine, Process *process) { return process->updateChange(machine); }
    virtual bool isChoice() { return true; }
    virtual State *choose(Machine *machine, Process *process)
    {
        bool handled;
        After after = 0;
        return change(machine, process, &handled, &after);
    }
    virtual State *change(Machine *machine, Process *process, bool *handled, After *after)
    {
        switch (process->getKind()) {
        case Idle::KIND_WANDER:
            return leaveFor<Wander>(machine, process);
        case Idle::KIND_STOP:
            return leaveFor<Stop>(machine, process);
        case Idle::KIND_PATROL:
            return leaveFor<Patrol>(machine, process);
        case Idle::KIND_AMBUSH:
            return leaveFor<Ambush>(machine, process);
        case Idle::KIND_WATCH:
            return leaveFor<Watch>(machine, process);
        case Idle::KIND_SPECIAL:
            return leaveFor<Special>(machine, process);
        default:
            return 0;
        }
    }
};

struct Wander : State {
    virtual s32 getId() { return STATE_WANDER; }
    virtual s32 update(Machine *machine, Process *process) { return process->updateWander(machine); }
    virtual State *change(Machine *machine, Process *process, bool *handled, After *after)
    {
        exit(machine, process);
        return Machine::initialState();
    }
};

struct Stop : State {
    virtual s32 getId() { return STATE_STOP; }
    virtual s32 update(Machine *machine, Process *process) { return process->updateStop(machine); }
    virtual State *change(Machine *machine, Process *process, bool *handled, After *after)
    {
        exit(machine, process);
        return Machine::initialState();
    }
};

struct Patrol : State {
    virtual s32 getId() { return STATE_PATROL; }
    virtual s32 update(Machine *machine, Process *process) { return process->updatePatrol(machine); }
    virtual State *change(Machine *machine, Process *process, bool *handled, After *after)
    {
        exit(machine, process);
        return Machine::initialState();
    }
};

struct Ambush : State {
    virtual s32 getId() { return STATE_AMBUSH; }
    virtual s32 update(Machine *machine, Process *process) { return process->updateAmbush(machine); }
    virtual State *change(Machine *machine, Process *process, bool *handled, After *after)
    {
        exit(machine, process);
        return Machine::initialState();
    }
    virtual State *jump(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onJump(machine);
        return 0;
    }
};

struct Watch : State {
    virtual s32 getId() { return STATE_WATCH; }
    virtual s32 update(Machine *machine, Process *process) { return process->updateWatch(machine); }
    virtual State *change(Machine *machine, Process *process, bool *handled, After *after)
    {
        exit(machine, process);
        return Machine::initialState();
    }
};

struct Special : State {
    virtual s32 getId() { return STATE_SPECIAL; }
    virtual s32 update(Machine *machine, Process *process) { return process->updateSpecial(machine); }
    virtual State *change(Machine *machine, Process *process, bool *handled, After *after)
    {
        exit(machine, process);
        return Machine::initialState();
    }
};

State *Machine::initialState()
{
    return stateObject<State, Change>();
}

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::change, &Machine::jump
};

ENEMY_DISPATCH
ENEMY_EVENT(change)
ENEMY_EVENT(jump)

/* the original names of the events and states, for the log */
extern "C" const char *gndIdle_eventNames[];
extern "C" const char *gndIdle_stateNames[];

ENEMY_LOG(LogTracer, gndIdle_eventNames, gndIdle_stateNames)

} // namespace idle
} // namespace enemy
