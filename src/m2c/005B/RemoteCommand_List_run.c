#include "common.h"
#include "m2c_macros.h"

M2C_UNK RemoteCommand_printf();
extern M2C_UNK D_00713910;

/* Answers the command ls with a joke, because there is nothing to list. */
void RemoteCommand_List_run(s32 arg0) {
    RemoteCommand_printf(arg0, &D_00713910);
    return;
}
