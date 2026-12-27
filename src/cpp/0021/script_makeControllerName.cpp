#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name { v4si a, b; Name() {} Name(const Name &o) : a(o.a), b(o.b) {} };

extern "C" {
extern s32 D_00647B78;
extern char D_006E1548[];
s32 sprintf(char *, const char *, ...);
Name Octaword_fromText(const char *s) throw();
}

/* Makes a new name with a running number for a Controller object without a name. */
extern "C" Name script_makeControllerName(void)
{
    char buf[64];
    sprintf(buf, D_006E1548, D_00647B78++);
    return Octaword_fromText(buf);
}
