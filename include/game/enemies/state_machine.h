#ifndef GAME_ENEMIES_STATE_MACHINE_H
#define GAME_ENEMIES_STATE_MACHINE_H

/*
 * The state machines of the enemies. The game made them with a generator from a chart of states: one namespace for each enemy, in
 * <enemy>_states.h, always with the same five classes.
 *
 *   Process   the enemy itself. It has a virtual function for each state and pass ("updateIdle"), one that runs when a state
 *             begins ("enterIdle"), and a few for events ("onStepSequence").
 *   State     a state, an object without data: there is one static object of each class below it (Idle, Damage, ...). It hands
 *             each pass on to the function of the process, and says for each event which state follows.
 *   Machine   what an enemy has as a member: its process, its present state and its tracer.
 *   Tracer, LogTracer   are told about all events and transitions. The log prints nothing any more, but it still has the names.
 *
 * In each frame the entity calls interact, update and preDraw of the process (create.cpp), and the process calls the function of
 * the same name of the present state, which calls the function of the process for this state:
 *
 *   zak_btk::Process::update(machine) -> machine->state->update(machine, process) -> process->updateIdle(machine)
 *
 * Something happens, for example a hit: machine->dispatch(EVENT_DAMAGE) calls state->damage(...). It returns the next state, or 0
 * if the present one stays, and the machine enters it. An event can come while another one is being handled.
 */

#include "game/types.h"

namespace enemy {

/* The only object of a state. */
template <class State, class Which> inline State *stateObject()
{
    static Which state;
    return &state;
}

} // namespace enemy

extern "C" {
/* The log of the state machines. depth counts how many events are being handled at the moment. In the game that was sold only the counter
 * is left: the loop over the depth, which printed spaces, has no body, and the texts are not used. */
void enemyLog_indent(s32 *depth);
void enemyLog_beginEvent(s32 *depth, const char *process, const char *state, const char *event);
void enemyLog_endEvent(s32 *depth, const char *process, const char *state, const char *event, u8 allowed, u8 handled);
void enemyLog_transition(s32 *depth, const char *process, const char *from, const char *to, u8 allowed);
}

#endif
