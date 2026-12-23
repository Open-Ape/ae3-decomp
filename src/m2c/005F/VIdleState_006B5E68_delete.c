#include "common.h"
extern s32 VIdleState_006B5E68_vtable[];
void func_00378190(void *);
void func_0041A3B0(void *);
void VIdleState_006B5E68_delete(void **self) { *self = VIdleState_006B5E68_vtable; func_00378190(self); func_0041A3B0(self); }
