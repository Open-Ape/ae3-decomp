#ifndef GAME_SYSTEM_CONSOLE_H
#define GAME_SYSTEM_CONSOLE_H

#include "common.h"

/*
 * Text on the screen for the developers. There are three consoles; each has a switch in the preferences (preference.h):
 *
 *   CONSOLE_TEMPORAL  left   "temporal_console"  what is printed is seen for one picture
 *   CONSOLE_MESSAGES  right  "message_console"   the last 20 lines stay
 *   CONSOLE_STATUS    below  "status_console"    for one picture, at any place: Console_moveTo, then Console_print
 *
 * In the finished game all functions that write letters (DebugText_setColor to DebugText_print) are empty. The texts are still put
 * together and thrown away again.
 *
 * Usual form: Console_print(DebugConsoles_getConsole(debugConsoles_get(), CONSOLE_STATUS), "%d", number);
 */

enum ConsoleKind {
    CONSOLE_TEMPORAL = 0,
    CONSOLE_MESSAGES = 1,
    CONSOLE_STATUS = 2
};

struct ConsoleCommand;

/* The contents of a console. 0x14 bytes. */
struct ConsoleText {
    ConsoleCommand *first;      /* 0x00: what has to be done when the console is drawn */
    ConsoleCommand *last;       /* 0x04 */
    s32 kind;                   /* 0x08: ConsoleKind */
    s32 column;                 /* 0x0C: where the line that is being written ends */
    s32 shownFor;               /* 0x10: CONSOLE_MESSAGES: how many more pictures the text is shown if it hides by itself */

    ConsoleText();
};

struct Console {
    ConsoleText *text;          /* 0x00 */

    Console();
};

/* 0x10 bytes. */
struct ConsoleSet {
    Console consoles[3];        /* 0x00: by ConsoleKind */
    u8 unknown_0C;              /* only set to 0 */

    ConsoleSet();
};

struct DebugConsoles {
    ConsoleSet *set;            /* 0x00 */

    DebugConsoles();
};

extern "C" {

/* The one object; made at the first call. */
DebugConsoles *debugConsoles_get();

/* Both once for each picture. update does nothing. draw shows the consoles that are switched on and empties the others.
 * view is the graphics library's list into which the picture is written. */
void DebugConsoles_update(DebugConsoles *self);
void DebugConsoles_draw(DebugConsoles *self, void *view);

Console *DebugConsoles_getConsole(DebugConsoles *self, s32 kind);

/* As printf; at most 2047 characters, and at most 255 for the consoles that break their lines (all except CONSOLE_STATUS). */
void Console_print(Console *self, const char *format, ...);

/* The place on the screen in pixels where the next text begins. Only for CONSOLE_STATUS. */
void Console_moveTo(Console *self, s32 x, s32 y);

/* Forgets all messages; does nothing for the other two consoles. Called when a stage begins. */
void Console_clearMessages(Console *self);

/* The text of the messages. Not called. */
char *console_getMessages();

}

#endif
