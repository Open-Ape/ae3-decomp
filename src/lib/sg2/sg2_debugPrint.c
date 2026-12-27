#include "common.h"

/* Sg2 error/assert report (file, line, function, format, ...): the message itself is compiled out, only the
 * "error raised" flag is set. The frame pointer and 32-byte local area come from a zero-length VLA (a message
 * buffer whose size is 0 in this build). */
s32 D_0072C5C4;

void sg2_setReportFlag(void);

void sg2_debugPrint(const char *file, s32 line, const char *func, const char *fmt, ...)
{
    int n = 0;
    char buf[n];

    if (D_0072C5C4 == 0) {
        sg2_setReportFlag();
    }
}
