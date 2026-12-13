#include "common.h"

extern "C" {
int sprintf(char *, const char *, ...);
extern const char D_00728EB0[];
char *func_0042A520(s32, const char *);
}

/* The six num_put overloads select the value type passed through sprintf. */
template <typename T>
static inline __attribute__((always_inline)) s32 format_number(char *out, const char *format,
                                                              T value, s32 precision)
{
    char *previous = func_0042A520(0, D_00728EB0);
    s32 count;

    if (precision >= 0) {
        count = sprintf(out, format, precision, value);
    } else {
        count = sprintf(out, format, value);
    }
    func_0042A520(0, previous);
    return count;
}

extern "C" s32 func_00622F40(char *out, const char *format, double value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}

extern "C" s32 func_00622FE0(char *out, const char *format, long double value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}

extern "C" s32 func_00623080(char *out, const char *format, long value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}

extern "C" s32 func_00623120(char *out, const char *format, unsigned long value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}

extern "C" s32 func_006231C0(char *out, const char *format, long long value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}

extern "C" s32 func_00623260(char *out, const char *format, unsigned long long value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}
