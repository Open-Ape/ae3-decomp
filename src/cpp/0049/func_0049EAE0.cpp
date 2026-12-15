#include "common.h"

struct Name {
    u128 a, b;
    Name(const char *) throw();
};

struct Field {
    u8 pad[0x38];
    Name *dest;
};
struct Reader {
    u8 pad[0x20];
    const char *p;
};

extern "C" s32 func_001659B8(const char *, char *, const char *);

extern "C" s32 func_0049EAE0(Field *field, Reader *reader)
{
    char buf[128];
    const char *p = reader->p;
    s32 n = func_001659B8(p, buf, 0);
    Name *out = field->dest;
    if (n >= 32)
        n = 31;
    *out = Name(buf);
    reader->p = p + n;
    return 1;
}
