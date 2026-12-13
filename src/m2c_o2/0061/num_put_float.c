#include "num_put_iterator.h"
#include "m2c_macros.h"

extern const char D_0069E63C[];
s32 func_004179C0(void *, char *, s8, s32);
s32 func_00622F40(char *, const char *, double, const void *, s32);
s32 func_00622FE0(char *, const char *, long double, const void *, s32);
void func_0061EEE8(OutputIterator *, void *, OutputIterator, void *, s8, const char *, s32);

OutputIterator *func_0061FDA0(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 modifier, double value)
{
    s32 requested = M2C_FIELD(stream, s32 *, 0);
    s32 precision;
    char format[16];
    s32 count;

    precision = requested > 16 ? 16 : requested;
    char *buffer = __builtin_alloca((M2C_FIELD(stream, u32 *, 8) & 4) ? 328 : 48);
    if (func_004179C0(stream, format, modifier, precision)) {
        count = func_00622F40(buffer, format, value, D_0069E63C, precision);
    } else {
        count = func_00622F40(buffer, format, value, D_0069E63C, -1);
    }
    OutputIterator copy = it;
    func_0061EEE8(out, facet, copy, stream, fill, buffer, count);
    return out;
}

OutputIterator *func_0061FEE8(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 modifier, long double value)
{
    s32 requested = M2C_FIELD(stream, s32 *, 0);
    s32 precision;
    char format[16];
    s32 count;

    precision = requested < 16 ? requested : 16;
    char *buffer = __builtin_alloca((M2C_FIELD(stream, u32 *, 8) & 4) ? 328 : 48);
    if (func_004179C0(stream, format, modifier, precision)) {
        count = func_00622FE0(buffer, format, value, D_0069E63C, precision);
    } else {
        count = func_00622FE0(buffer, format, value, D_0069E63C, -1);
    }
    OutputIterator copy = it;
    func_0061EEE8(out, facet, copy, stream, fill, buffer, count);
    return out;
}
