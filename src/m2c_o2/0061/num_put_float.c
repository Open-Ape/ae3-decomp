#include "num_put_iterator.h"
#include "m2c_macros.h"

extern const char D_0069E63C[];
s32 std_num_base_S_format_float(void *, char *, s8, s32);
s32 std_convert_from_v_double(char *, const char *, double, const void *, s32);
s32 std_convert_from_v_long_double(char *, const char *, long double, const void *, s32);
void std_num_put_char_M_widen_float(OutputIterator *, void *, OutputIterator, void *, s8, const char *, s32);

/* Turns a double into text with at most 16 digits of precision, following the stream flags, then has it grouped and
 * written. */
OutputIterator *std_num_put_char_M_convert_float_double(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 modifier, double value)
{
    s32 requested = M2C_FIELD(stream, s32 *, 0);
    s32 precision;
    char format[16];
    s32 count;

    precision = requested > 16 ? 16 : requested;
    char *buffer = __builtin_alloca((M2C_FIELD(stream, u32 *, 8) & 4) ? 328 : 48);
    if (std_num_base_S_format_float(stream, format, modifier, precision)) {
        count = std_convert_from_v_double(buffer, format, value, D_0069E63C, precision);
    } else {
        count = std_convert_from_v_double(buffer, format, value, D_0069E63C, -1);
    }
    OutputIterator copy = it;
    std_num_put_char_M_widen_float(out, facet, copy, stream, fill, buffer, count);
    return out;
}

/* Turns a long double into text with at most 16 digits of precision, following the stream flags, then has it grouped
 * and written. */
OutputIterator *std_num_put_char_M_convert_float_long_double(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 modifier, long double value)
{
    s32 requested = M2C_FIELD(stream, s32 *, 0);
    s32 precision;
    char format[16];
    s32 count;

    precision = requested < 16 ? requested : 16;
    char *buffer = __builtin_alloca((M2C_FIELD(stream, u32 *, 8) & 4) ? 328 : 48);
    if (std_num_base_S_format_float(stream, format, modifier, precision)) {
        count = std_convert_from_v_long_double(buffer, format, value, D_0069E63C, precision);
    } else {
        count = std_convert_from_v_long_double(buffer, format, value, D_0069E63C, -1);
    }
    OutputIterator copy = it;
    std_num_put_char_M_widen_float(out, facet, copy, stream, fill, buffer, count);
    return out;
}
