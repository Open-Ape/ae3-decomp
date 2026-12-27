#ifndef GAME_TEXT_REMOTE_COMMAND_H
#define GAME_TEXT_REMOTE_COMMAND_H

#include "game/types.h"

/* Table of virtual functions: RemoteCommand_vtable.A derived class
 * begins with RemoteCommand_FIELDS. */
#define RemoteCommand_FIELDS \
    const void *vtable;                 /* 0x00 */ \
    char *unknown_4;                    /* 0x04 */ \
    void *unknown_8;                    /* 0x08 */ \
    void *v_f;                          /* 0x0C */ \
    void *v_e;                          /* 0x10 */ \
    char *unknown_14;                   /* 0x14 */ \
    void *stream;                       /* 0x18 */

typedef struct RemoteCommand {
    RemoteCommand_FIELDS
} RemoteCommand;

#endif
