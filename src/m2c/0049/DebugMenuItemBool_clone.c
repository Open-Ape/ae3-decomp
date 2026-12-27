#include "common.h"
#include "m2c_macros.h"

s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK **operator_new();
extern M2C_UNK DebugMenuItemBool_vtable;

typedef struct { void *vt; s32 x; s32 y; } SD4;
/* Makes a copy of a switch line when it is added to a list of the debug menu; both lines change the same bool. */
SD4 *DebugMenuItemBool_clone(SD4 *arg0) { SD4 *p = (SD4 *)operator_new(0xC); p->vt = &DebugMenuItemBool_vtable; p->x = arg0->x; p->y = arg0->y; return p; }
