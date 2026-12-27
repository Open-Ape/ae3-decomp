/* matching device: -fno-schedule-insns preserves the instruction order. */
#include "common.h"

#include <stdarg.h>
#include "game/text/RemoteCommand.h"

s32 vsnprintf(char *, u32, const char *, va_list);
u32 strlen(const char *);
/* The C++ string append returns a reference to its destination. */
typedef struct String String;
String *string_appendCharsN(String *, const char *, u32);

/* printf-style write to the object's text stream */
void RemoteCommand_printf(RemoteCommand *self, const char *fmt, ...)
{
    char text[0x800];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(text, 0x800, fmt, ap);
    va_end(ap);
    u32 n = strlen(text);
    string_appendCharsN((String *)(u8 *)&self->stream, text, n);
}
