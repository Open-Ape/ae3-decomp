
/* Does nothing; the place, after the stage files are loaded, is probably left over from an earlier version of the game. */
void field_emptyStepAfterFiles(void) {
}

/* Does nothing; probably the counterpart of the empty steps at the start of an area, called when the area is left. */
void field_emptyStepAtEnd(void) {
}

/* Does nothing; gets the process list of the scene, probably because it once added something to it. */
void field_emptyStepWithProcesses(void) {
}

extern int D_00647A5C;
/* The table of all objects as a process of the scene, so that the scene draws and updates the objects each frame. */
int entities_getProcess(void) {
    return D_00647A5C;
}

/* The object that the handle refers to, without a check whether it still lives; nobody calls it. */
int EntityHandle_getPointer(char *p) {
    return *(int *)(p + 0);
}

/* The object that the handle refers to, without a check whether it still lives. */
int EntityHandle_get(char *p) {
    return *(int *)(p + 0);
}

extern int D_00647A84;
/* The camera whose view is shown now, or 0. */
int cameras_getCurrent(void) {
    return D_00647A84;
}

extern char D_00647A90[];
/* Name of the camera that was in use before the current one; helps to decide whether the player is visible during a
 * blend. */
void *cameras_getPreviousName(void) {
    return D_00647A90;
}

extern char WatchedTarget_vtable[];
/* Destroys a camera target that does nothing; called for the static one at the end of the program. */
void NullCameraTarget_destruct(char *p) {
    *(void **)(p + 0) = WatchedTarget_vtable;
}

extern int D_00647B70;
/* Reports whether the stage allows weather and animations to advance, independently of the debug pause. */
int sceneUpdate_isRunning(void) {
    return D_00647B70;
}

/* Starts with neither body nor key as debris; called when an enemy is made. */
void EnemyDebris_construct(char *p) {
    *(int *)(p + 0) = 0;
    *(int *)(p + 4) = 0;
}
