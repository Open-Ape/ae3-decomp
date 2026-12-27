#include "common.h"
#include "m2c_macros.h"

s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK **operator_new();
extern M2C_UNK DebugMenuItemChoice_vtable;

typedef struct { void *vt; s32 x; } S68;
/* Makes a copy of a selectable line of the debug menu when it is added to a list. */
S68 *DebugMenuItemChoice_clone(S68 *arg0) { S68 *p = (S68 *)operator_new(8); p->x = arg0->x; p->vt = &DebugMenuItemChoice_vtable; return p; }
