#include "common.h"

extern "C" s32 *_Znwj(s32);
extern "C" s32 EntityStateMachine_construct(void *);

/* Copy of the constructor for derived classes: creates the state machine behind the handle and notes the object it
 * belongs to. */
extern "C" void EntityStateMachineHandle_construct_base(s32 **arg0, s32 arg1) {
  s32 *temp_2;
  temp_2 = _Znwj(0x40);
  EntityStateMachine_construct(temp_2);
  *arg0 = temp_2;
  *temp_2 = arg1;
}
