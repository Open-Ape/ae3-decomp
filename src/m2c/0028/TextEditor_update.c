#include "common.h"

s32 TaskList_update();

/* Runs the tasks of the on-screen keyboard for one frame; false as soon as it has closed and the text can be read. */
s32 TextEditor_update(void *arg0) {
    return TaskList_update(arg0) != 0;
}
