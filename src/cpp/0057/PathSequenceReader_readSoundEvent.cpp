#include "common.h"

struct Name { u128 a, b; };
/* Layout inferred from the append stride and the attribute stores. */
struct SingleRecord { Name name; float time; };
struct SingleRecords { SingleRecord *first, *last, *limit; };
struct SingleRecordSource { u8 pad[0x48]; SingleRecords records; };

extern "C" void vector_pushBack_PathSequenceSound(SingleRecords *, const SingleRecord &);
extern "C" Name Octaword_fromText(const char *);
extern "C" float atoff(const char *);
extern "C" int strcmp(const char *, const char *);
extern const char D_00708170[], D_007081A0[];
extern const float game_pictureTime;

/* Adds a sound to the sequence with the time at which it is played; the frame becomes seconds. */
extern "C" void PathSequenceReader_readSoundEvent(SingleRecordSource *src, const char **attr)
{
    {
        /* The append takes a stack record before the attribute loop fills its fields. */
        SingleRecord entry;
        vector_pushBack_PathSequenceSound(&src->records, entry);
    }
    SingleRecord &r = src->records.last[-1];
    for (; *attr; attr += 2) {
        if (!strcmp(attr[0], D_00708170))
            r.time = atoff(attr[1]) * game_pictureTime;
        else if (!strcmp(attr[0], D_007081A0))
            r.name = Octaword_fromText(attr[1]);
    }
}
