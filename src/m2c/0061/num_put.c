#include "num_put_iterator.h"

OutputIterator *func_0061FA00(OutputIterator *, void *, OutputIterator, void *, s8, s8, s8, long);
OutputIterator *func_0061FAE8(OutputIterator *, void *, OutputIterator, void *, s8, s8, s8, unsigned long);
OutputIterator *func_0061FBD0(OutputIterator *, void *, OutputIterator, void *, s8, s8, s8, long long);
OutputIterator *func_0061FCB8(OutputIterator *, void *, OutputIterator, void *, s8, s8, s8, unsigned long long);
OutputIterator *func_0061FDA0(OutputIterator *, void *, OutputIterator, void *, s8, s8, double);
OutputIterator *func_0061FEE8(OutputIterator *, void *, OutputIterator, void *, s8, s8, long double);
extern const char D_0069E63C[];
void func_00417AA0(void *, char *, s8, s8);
s32 func_00623080(char *, const char *, long, const void *, s32);
void func_0061F160(OutputIterator *, void *, OutputIterator, void *, s8, const char *, s32);
s32 func_00623120(char *, const char *, unsigned long, const void *, s32);
s32 func_006231C0(char *, const char *, long long, const void *, s32);
s32 func_00623260(char *, const char *, unsigned long long, const void *, s32);

OutputIterator *func_0061F748(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, long value)
{
    OutputIterator copy = it;
    func_0061FA00(out, facet, copy, stream, fill, 'd', 0, value);
    return out;
}

OutputIterator *func_0061F7A0(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, unsigned long value)
{
    OutputIterator copy = it;
    func_0061FAE8(out, facet, copy, stream, fill, 'u', 0, value);
    return out;
}

OutputIterator *func_0061F7F8(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, long long value)
{
    OutputIterator copy = it;
    func_0061FBD0(out, facet, copy, stream, fill, 'd', 'l', value);
    return out;
}

OutputIterator *func_0061F850(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, unsigned long long value)
{
    OutputIterator copy = it;
    func_0061FCB8(out, facet, copy, stream, fill, 'u', 'l', value);
    return out;
}

OutputIterator *func_0061F8A8(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, double value)
{
    OutputIterator copy = it;
    func_0061FDA0(out, facet, copy, stream, fill, 0, value);
    return out;
}

OutputIterator *func_0061F8F8(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, long double value)
{
    OutputIterator copy = it;
    func_0061FEE8(out, facet, copy, stream, fill, 'L', value);
    return out;
}

OutputIterator *func_0061FA00(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 specifier, s8 modifier, long value)
{
    char buffer[64];
    char format[16];
    s32 count;

    func_00417AA0(stream, format, specifier, modifier);
    count = func_00623080(buffer, format, value, D_0069E63C, -1);
    OutputIterator copy = it;
    func_0061F160(out, facet, copy, stream, fill, buffer, count);
    return out;
}

OutputIterator *func_0061FAE8(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 specifier, s8 modifier, unsigned long value)
{
    char buffer[64];
    char format[16];
    s32 count;

    func_00417AA0(stream, format, specifier, modifier);
    count = func_00623120(buffer, format, value, D_0069E63C, -1);
    OutputIterator copy = it;
    func_0061F160(out, facet, copy, stream, fill, buffer, count);
    return out;
}

OutputIterator *func_0061FBD0(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 specifier, s8 modifier, long long value)
{
    char buffer[64];
    char format[16];
    s32 count;

    func_00417AA0(stream, format, specifier, modifier);
    count = func_006231C0(buffer, format, value, D_0069E63C, -1);
    OutputIterator copy = it;
    func_0061F160(out, facet, copy, stream, fill, buffer, count);
    return out;
}

OutputIterator *func_0061FCB8(OutputIterator *out, void *facet, OutputIterator it, void *stream, s8 fill, s8 specifier, s8 modifier, unsigned long long value)
{
    char buffer[64];
    char format[16];
    s32 count;

    func_00417AA0(stream, format, specifier, modifier);
    count = func_00623260(buffer, format, value, D_0069E63C, -1);
    OutputIterator copy = it;
    func_0061F160(out, facet, copy, stream, fill, buffer, count);
    return out;
}
