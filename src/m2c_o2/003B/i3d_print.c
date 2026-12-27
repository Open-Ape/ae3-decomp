#include "common.h"
#include <stdio.h>

extern int vsprintf(char *, const char *, va_list);
extern struct { s32 pad0; s32 pad4; FILE *out; } *_impure_ptr;

/* Prints a formatted message of the graphics library at once, for example when program and library come from different
 * versions. */
s32 i3d_print(const char *fmt, ...) {
    char buf[1024];
    va_list ap;

    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    printf(buf);
    fflush(_impure_ptr->out);
    return 0;
}
