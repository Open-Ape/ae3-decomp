#include "common.h"
#include <stdarg.h>

/* Sg2 error/assert report (file, line, function, format, ...): raises the error flag (func_00403AF0) once,
 * prints the location header and the formatted message, then stops at a break. Same signature as
 * func_00403BA8, whose message is compiled out. va_start between the flag check and the header printf gives
 * retail's register order (s1 file, s2 line, s3 fmt). The break 0 has no C form (__builtin_trap gives teq). */
s32 D_0072C5C4;
extern char D_00727BE0[];
extern char D_0072C5C8[];

void func_00403AF0(void);
s32 func_004387C8(const char *fmt, ...);
s32 func_004326F8(char *buf, const char *fmt, va_list ap);

void func_00403B00(const char *file, s32 line, const char *func, const char *fmt, ...) {
    char buf[0x400];
    va_list ap;

    if (D_0072C5C4 == 0) {
        func_00403AF0();
    }
    va_start(ap, fmt);
    func_004387C8(D_00727BE0, file, line, func);
    func_004326F8(buf, fmt, ap);
    func_004387C8(buf);
    func_004387C8(D_0072C5C8);
    __asm__ volatile("break 0");
}
