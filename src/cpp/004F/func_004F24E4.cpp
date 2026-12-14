#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
};
struct Entry { const char *key, *value; int id; };
struct Output { int id; Name name; };
extern "C" Entry D_006AE7B0[];
extern "C" int strcmp(const char *, const char *);

extern "C" void func_004F24E4(Output *out, const char *key)
{
    for (Entry *p = D_006AE7B0; p->key; ++p) {
        if (strcmp(key, p->key) == 0) {
            out->id = p->id;
            out->name = Name(p->value);
            return;
        }
    }
    out->id = 12;
}
