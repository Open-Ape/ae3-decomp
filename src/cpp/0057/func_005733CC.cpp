#include "common.h"

struct Name { u128 a, b; };
/* Layout inferred from the append stride and the attribute stores. */
struct SingleRecord { Name name; float time; };
struct SingleRecords { SingleRecord *first, *last, *limit; };
struct SingleRecordSource { u8 pad[0x48]; SingleRecords records; };

extern "C" void func_0057375C(SingleRecords *, const SingleRecord &);
extern "C" Name Octaword_fromText(const char *);
extern "C" float atoff(const char *);
extern "C" int strcmp(const char *, const char *);
extern const char D_00708170[], D_007081A0[];
extern const float D_00635488;

extern "C" void func_005733CC(SingleRecordSource *src, const char **attr)
{
    {
        /* The append takes a stack record before the attribute loop fills its fields. */
        SingleRecord entry;
        func_0057375C(&src->records, entry);
    }
    SingleRecord &r = src->records.last[-1];
    for (; *attr; attr += 2) {
        if (!strcmp(attr[0], D_00708170))
            r.time = atoff(attr[1]) * D_00635488;
        else if (!strcmp(attr[0], D_007081A0))
            r.name = Octaword_fromText(attr[1]);
    }
}
