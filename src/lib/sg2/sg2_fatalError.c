#include "common.h"
#include <stdarg.h>

/* Sg2 error/assert report (file, line, function, format, ...): raises the error flag (sg2_setReportFlag) once,
 * prints the location header and the formatted message, then stops at a break. Same signature as
 * sg2_debugPrint, whose message is compiled out. va_start between the flag check and the header printf gives
 * retail's register order (s1 file, s2 line, s3 fmt). The break 0 has no C form (__builtin_trap gives teq). */
s32 D_0072C5C4;
extern char D_00727BE0[];
extern char D_0072C5C8[];

void sg2_setReportFlag(void);
void scePrintf(const char *fmt, ...);
s32 vsprintf(char *buf, const char *fmt, va_list ap);

void sg2_fatalError(const char *file, s32 line, const char *func, const char *fmt, ...) {
    char buf[0x400];
    va_list ap;

    if (D_0072C5C4 == 0) {
        sg2_setReportFlag();
    }
    va_start(ap, fmt);
    scePrintf(D_00727BE0, file, line, func);
    vsprintf(buf, fmt, ap);
    scePrintf(buf);
    scePrintf(D_0072C5C8);
    __asm__ volatile("break 0");
}
