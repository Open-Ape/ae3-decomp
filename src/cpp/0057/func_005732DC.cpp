#include "common.h"

struct Name { u128 a, b; };
/* Layout inferred from the append stride and the attribute stores. */
struct PairRecord { Name first, second; float time; };
struct PairRecords { PairRecord *first, *last, *limit; };
struct PairRecordSource { u8 pad[0x3C]; PairRecords records; };

extern "C" void func_005736E4(PairRecords *, const PairRecord &);
extern "C" Name Octaword_fromText(const char *);
extern "C" float atoff(const char *);
extern "C" int strcmp(const char *, const char *);
extern const char D_00708170[], D_00708180[], D_00708190[];
extern const float D_00635488;

extern "C" void func_005732DC(PairRecordSource *src, const char **attr)
{
    {
        /* The append takes a stack record before the attribute loop fills its fields. */
        PairRecord entry;
        func_005736E4(&src->records, entry);
    }
    PairRecord &r = src->records.last[-1];
    for (; *attr; attr += 2) {
        if (!strcmp(attr[0], D_00708170))
            r.time = atoff(attr[1]) * D_00635488;
        else if (!strcmp(attr[0], D_00708180))
            r.first = Octaword_fromText(attr[1]);
        else if (!strcmp(attr[0], D_00708190))
            r.second = Octaword_fromText(attr[1]);
    }
}
