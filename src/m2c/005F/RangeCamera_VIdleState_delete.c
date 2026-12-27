#include "common.h"
extern s32 RangeCamera_VIdleState_vtable[];
void EntityState_destruct_base(void *);
void operator_delete(void *);
/* Destroys the idle state of a range camera and frees its memory; called when it is replaced or its owner goes. */
void RangeCamera_VIdleState_delete(void **self) { *self = RangeCamera_VIdleState_vtable; EntityState_destruct_base(self); operator_delete(self); }
