#include "common.h"

extern "C" {
int sprintf(char *, const char *, ...);
extern const char D_00728EB0[];
char *setlocale(s32, const char *);
}

/* The six num_put overloads select the value type passed through sprintf. */
template <typename T>
static inline __attribute__((always_inline)) s32 format_number(char *out, const char *format,
                                                              T value, s32 precision)
{
    char *previous = setlocale(0, D_00728EB0);
    s32 count;

    if (precision >= 0) {
        count = sprintf(out, format, precision, value);
    } else {
        count = sprintf(out, format, value);
    }
    setlocale(0, previous);
    return count;
}

/* Prints a double into a buffer with sprintf in the C locale, the only one this C library knows; returns the length. */
extern "C" s32 std_convert_from_v_double(char *out, const char *format, double value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}

/* Formats a long double into the caller's buffer with optional precision and returns the number of characters written. */
extern "C" s32 std_convert_from_v_long_double(char *out, const char *format, long double value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}

/* Prints a long into a buffer with sprintf in the C locale, the only one this C library knows; returns the length. */
extern "C" s32 std_convert_from_v_long(char *out, const char *format, long value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}

/* Prints an unsigned long into a buffer with sprintf in the C locale, the only one this C library knows; returns the
 * length. */
extern "C" s32 std_convert_from_v_unsigned_long(char *out, const char *format, unsigned long value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}

/* Prints a long long into a buffer with sprintf in the C locale, the only one this C library knows; returns the length. */
extern "C" s32 std_convert_from_v_long_long(char *out, const char *format, long long value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}

/* Prints an unsigned long long into a buffer with sprintf in the C locale, the only one this C library knows; returns
 * the length. */
extern "C" s32 std_convert_from_v_unsigned_long_long(char *out, const char *format, unsigned long long value, const void *locale, s32 precision)
{
    return format_number(out, format, value, precision);
}
