#include "common.h"

struct Name { u128 a, b; };
struct Record { Name name; float start, rate, end; };
struct Source { u8 pad[0x30]; Record *first, *last, *limit; };

extern "C" void func_0057367C(Record **, const Record &);
extern "C" Name Octaword_fromText(const char *);
extern "C" float atoff(const char *);
extern "C" int strcmp(const char *, const char *);
extern const char D_00708118[], D_00708128[], D_00708140[], D_00708158[];
extern const float D_00635488;

extern "C" void func_005731C8(Source *src, const char **attr)
{
    {
        Record entry;
        func_0057367C(&src->first, entry);
    }
    Record &r = src->last[-1];
    for (; *attr; attr += 2) {
        if (!strcmp(attr[0], D_00708118))
            r.end = atoff(attr[1]) * D_00635488;
        else if (!strcmp(attr[0], D_00708128))
            r.name = Octaword_fromText(attr[1]);
        else if (!strcmp(attr[0], D_00708140))
            r.start = atoff(attr[1]) * D_00635488;
        else if (!strcmp(attr[0], D_00708158))
            r.rate = atoff(attr[1]);
    }
}
