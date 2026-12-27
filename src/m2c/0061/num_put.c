#include "num_put_iterator.h"

OutputIterator *std_num_put_char_M_convert_int_long(OutputIterator *, void *, OutputIterator, void *, s8, s8, s8, long);
OutputIterator *std_num_put_char_M_convert_int_unsigned_long(OutputIterator *, void *, OutputIterator, void *, s8, s8, s8, unsigned long);
OutputIterator *std_num_put_char_M_convert_int_long_long(OutputIterator *, void *, OutputIterator, void *, s8, s8, s8, long long);
OutputIterator *std_num_put_char_M_convert_int_unsigned_long_long(OutputIterator *, void *, OutputIterator, void *, s8, s8, s8, unsigned long long);
OutputIterator *std_num_put_char_M_convert_float_double(OutputIterator *, void *, OutputIterator, void *, s8, s8, double);
OutputIterator *std_num_put_char_M_convert_float_long_double(OutputIterator *, void *, OutputIterator, void *, s8, s8, long double);
extern const char D_0069E63C[];
void std_num_base_S_format_int(void *, char *, s8, s8);
s32 std_convert_from_v_long(char *, const char *, long, const void *, s32);
void std_num_put_char_M_widen_int(OutputIterator *, void *, OutputIterator, void *, s8, const char *, s32);
s32 std_convert_from_v_unsigned_long(char *, const char *, unsigned long, const void *, s32);
s32 std_convert_from_v_long_long(char *, const char *, long long, const void *, s32);
s32 std_convert_from_v_unsigned_long_long(char *, const char *, unsigned long long, const void *, s32);

/* Writes a signed number of type long, 64 bits in this program, to a stream in the format that the stream is set to. */
OutputIterator *std_num_put_char_do_put_long(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, long value)
{
    OutputIterator copy = it;
    std_num_put_char_M_convert_int_long(out, facet, copy, stream, fill, 'd', 0, value);
    return out;
}

/* Writes an unsigned number of type long, 64 bits in this program, to a stream in the format that the stream is set to. */
OutputIterator *std_num_put_char_do_put_unsigned_long(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, unsigned long value)
{
    OutputIterator copy = it;
    std_num_put_char_M_convert_int_unsigned_long(out, facet, copy, stream, fill, 'u', 0, value);
    return out;
}

/* Writes a signed 64-bit number to a stream in the format that the stream is set to. */
OutputIterator *std_num_put_char_do_put_long_long(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, long long value)
{
    OutputIterator copy = it;
    std_num_put_char_M_convert_int_long_long(out, facet, copy, stream, fill, 'd', 'l', value);
    return out;
}

/* Writes an unsigned 64-bit number to a stream in the format that the stream is set to. */
OutputIterator *std_num_put_char_do_put_unsigned_long_long(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, unsigned long long value)
{
    OutputIterator copy = it;
    std_num_put_char_M_convert_int_unsigned_long_long(out, facet, copy, stream, fill, 'u', 'l', value);
    return out;
}

/* Writes a number of type double to a stream in the format that the stream is set to. */
OutputIterator *std_num_put_char_do_put_double(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, double value)
{
    OutputIterator copy = it;
    std_num_put_char_M_convert_float_double(out, facet, copy, stream, fill, 0, value);
    return out;
}

/* Writes a number of type long double to a stream in the format that the stream is set to. */
OutputIterator *std_num_put_char_do_put_long_double(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, long double value)
{
    OutputIterator copy = it;
    std_num_put_char_M_convert_float_long_double(out, facet, copy, stream, fill, 'L', value);
    return out;
}

/* Turns a signed number of type long, 64 bits in this program, into text with a printf format made from the stream
 * flags, then has it grouped and written. */
OutputIterator *std_num_put_char_M_convert_int_long(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 specifier, s8 modifier, long value)
{
    char buffer[64];
    char format[16];
    s32 count;

    std_num_base_S_format_int(stream, format, specifier, modifier);
    count = std_convert_from_v_long(buffer, format, value, D_0069E63C, -1);
    OutputIterator copy = it;
    std_num_put_char_M_widen_int(out, facet, copy, stream, fill, buffer, count);
    return out;
}

/* Formats an unsigned long according to stream settings and passes the digits on for localized output. */
OutputIterator *std_num_put_char_M_convert_int_unsigned_long(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 specifier, s8 modifier, unsigned long value)
{
    char buffer[64];
    char format[16];
    s32 count;

    std_num_base_S_format_int(stream, format, specifier, modifier);
    count = std_convert_from_v_unsigned_long(buffer, format, value, D_0069E63C, -1);
    OutputIterator copy = it;
    std_num_put_char_M_widen_int(out, facet, copy, stream, fill, buffer, count);
    return out;
}

/* Turns a signed 64-bit number into text with a printf format made from the stream flags, then has it grouped and
 * written. */
OutputIterator *std_num_put_char_M_convert_int_long_long(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 specifier, s8 modifier, long long value)
{
    char buffer[64];
    char format[16];
    s32 count;

    std_num_base_S_format_int(stream, format, specifier, modifier);
    count = std_convert_from_v_long_long(buffer, format, value, D_0069E63C, -1);
    OutputIterator copy = it;
    std_num_put_char_M_widen_int(out, facet, copy, stream, fill, buffer, count);
    return out;
}

/* Turns an unsigned 64-bit number into text with a printf format made from the stream flags, then has it grouped and
 * written. */
OutputIterator *std_num_put_char_M_convert_int_unsigned_long_long(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 specifier, s8 modifier, unsigned long long value)
{
    char buffer[64];
    char format[16];
    s32 count;

    std_num_base_S_format_int(stream, format, specifier, modifier);
    count = std_convert_from_v_unsigned_long_long(buffer, format, value, D_0069E63C, -1);
    OutputIterator copy = it;
    std_num_put_char_M_widen_int(out, facet, copy, stream, fill, buffer, count);
    return out;
}
