#ifndef GAME_OBJECTS_TRAP_RENDER_H
#define GAME_OBJECTS_TRAP_RENDER_H

#include "game/cinema/SceneProcess.h"

/* Table of virtual functions: TrapRender_vtable, below SceneProcess.*/
typedef struct TrapRender {
    SceneProcess_FIELDS
} TrapRender;

#endif
