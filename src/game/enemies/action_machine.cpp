/*
 * The two states of an action, Idle and Busy, and the log of its machine. action.h explains the whole. The game made these classes with the same
 * generator as the states of the enemies (state_machine.h).
 */
#include "game/enemies/action.h"
#include "game/enemies/state_machine.h"

namespace enemy {

struct ActionIdle : ActionState {
    virtual s32 getId() { return ACTION_IDLE; }
    virtual s32 interact(ActionMachine *machine, Action *action) { return action->interactIdle(machine); }
    virtual s32 update(ActionMachine *machine, Action *action) { return action->updateIdle(machine); }
    virtual s32 preDraw(ActionMachine *machine, Action *action) { return action->preDrawIdle(machine); }
    virtual ActionState *cancel(ActionMachine *machine, Action *action, bool *handled, ActionFollowUp *followUp)
    {
        *handled = false;
        action->onIgnoredEvent(getId(), ACTION_CANCEL);
        return 0;
    }
    virtual ActionState *complete(ActionMachine *machine, Action *action, bool *handled, ActionFollowUp *followUp)
    {
        *handled = false;
        action->onIgnoredEvent(getId(), ACTION_COMPLETE);
        return 0;
    }
    virtual ActionState *request(ActionMachine *machine, Action *action, bool *handled, ActionFollowUp *followUp);
};

struct ActionBusy : ActionState {
    virtual s32 getId() { return ACTION_BUSY; }
    virtual s32 interact(ActionMachine *machine, Action *action) { return action->interactBusy(machine); }
    virtual s32 update(ActionMachine *machine, Action *action) { return action->updateBusy(machine); }
    virtual s32 preDraw(ActionMachine *machine, Action *action) { return action->preDrawBusy(machine); }
    virtual ActionState *cancel(ActionMachine *machine, Action *action, bool *handled, ActionFollowUp *followUp)
    {
        *followUp = &Action::onCancelled;
        if (action->tryCancel(machine)) {
            exit(machine, action);
            return ActionMachine::initialState();
        }
        return 0;
    }
    virtual ActionState *complete(ActionMachine *machine, Action *action, bool *handled, ActionFollowUp *followUp)
    {
        *followUp = &Action::onCompleted;
        if (action->tryComplete(machine)) {
            exit(machine, action);
            return ActionMachine::initialState();
        }
        return 0;
    }
    virtual ActionState *request(ActionMachine *machine, Action *action, bool *handled, ActionFollowUp *followUp)
    {
        action->onRequestedAgain(machine);
        return 0;
    }
};

/* 0: does not start; then the action has already said why. */
ActionState *ActionIdle::request(ActionMachine *machine, Action *action, bool *handled, ActionFollowUp *followUp)
{
    if (action->tryStart(machine)) {
        exit(machine, action);
        return stateObject<ActionState, ActionBusy>();
    }
    return 0;
}

ActionState *ActionMachine::initialState()
{
    return stateObject<ActionState, ActionIdle>();
}

bool ActionTracer::mayEnter(ActionMachine *machine, s32 from, s32 to)
{
    return true;
}

/* The original names, in the order of the enums. A state of 0 stands for the present one. */
extern "C" const char *action_eventNames[];
extern "C" const char *action_stateNames[];

static inline const char *nameOf(ActionMachine *machine, s32 state)
{
    if (state == 0)
        state = machine->state->getId();
    return action_stateNames[state];
}

void ActionLogTracer::entered(ActionMachine *machine, s32 from, s32 to, bool done)
{
    const char *next = nameOf(machine, to);
    const char *before = nameOf(machine, from);
    enemyLog_transition(depth, machine->action->getName(), before, next, done);
}

bool ActionLogTracer::mayDispatch(ActionMachine *machine, s32 state, s32 event)
{
    const char *name = action_eventNames[event];
    const char *present = nameOf(machine, state);
    enemyLog_beginEvent(depth, machine->action->getName(), present, name);
    return true;
}

void ActionLogTracer::dispatched(ActionMachine *machine, s32 state, s32 event, bool allowed, bool handled)
{
    const char *name = action_eventNames[event];
    const char *present = nameOf(machine, state);
    enemyLog_endEvent(depth, machine->action->getName(), present, name, allowed, handled);
}

} // namespace enemy
