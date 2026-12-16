/* matching device: -fno-schedule-insns preserves the instruction order. */
#include "common.h"

#include <stdarg.h>

s32 vsnprintf(char *, u32, const char *, va_list);
u32 strlen(const char *);
/* The C++ string append returns a reference to its destination. */
typedef struct String String;
String *func_00627600(String *, const char *, u32);

typedef struct {
    u8 pad[0x18];
    u8 stream[1];
} Object;

/* printf-style write to the object's text stream */
void func_00358388(Object *self, const char *fmt, ...)
{
    char text[0x800];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(text, 0x800, fmt, ap);
    va_end(ap);
    u32 n = strlen(text);
    func_00627600((String *)self->stream, text, n);
}
