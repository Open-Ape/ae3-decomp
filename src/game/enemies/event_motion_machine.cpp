/*
 * The state machine of a motion that sends an event to an enemy on foot when it is over (event_motion.h).
 */
#include "game/enemies/event_motion.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace event_motion {

struct Last;
struct Playing;

struct Idle : State {
    virtual s32 getId() { return STATE_IDLE; }
    virtual s32 update(Machine *machine, Process *process) { return process->updateIdle(machine); }
    virtual State *play(Machine *machine, Process *process, bool *handled, After *after)
    {
        if (process->play(machine)) {
            exit(machine, process);
            return stateObject<State, Playing>();
        }
        return 0;
    }
};

struct Playing : State {
    virtual s32 getId() { return STATE_PLAYING; }
    virtual s32 update(Machine *machine, Process *process) { return process->updatePlaying(machine); }
    virtual State *waitForLast(Machine *machine, Process *process, bool *handled, After *after)
    {
        return leaveFor<Last>(machine, process);
    }
    virtual State *over(Machine *machine, Process *process, bool *handled, After *after)
    {
        if (process->sendEvent(machine)) {
            exit(machine, process);
            return Machine::initialState();
        }
        return 0;
    }
    virtual State *endClip(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->endClip(machine);
        return 0;
    }
    virtual State *stop(Machine *machine, Process *process, bool *handled, After *after)
    {
        if (process->mayStop(machine)) {
            exit(machine, process);
            return Machine::initialState();
        }
        return 0;
    }
};

struct Last : State {
    virtual s32 getId() { return STATE_LAST; }
    virtual s32 update(Machine *machine, Process *process) { return process->updateLast(machine); }
    virtual State *over(Machine *machine, Process *process, bool *handled, After *after)
    {
        if (process->sendEvent(machine)) {
            exit(machine, process);
            return Machine::initialState();
        }
        return 0;
    }
    virtual State *stop(Machine *machine, Process *process, bool *handled, After *after)
    {
        exit(machine, process);
        return Machine::initialState();
    }
};

State *Machine::initialState()
{
    return stateObject<State, Idle>();
}

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::waitForLast, &Machine::over, &Machine::endClip, &Machine::play, &Machine::stop
};

ENEMY_DISPATCH
ENEMY_EVENT(waitForLast)
ENEMY_EVENT(over)
ENEMY_EVENT(endClip)
ENEMY_EVENT(play)
ENEMY_EVENT(stop)

} // namespace event_motion
} // namespace enemy
