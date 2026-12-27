#include "common.h"

struct Name { u128 a, b; };
struct Record { Name name; float start, rate, end; };
struct Source { u8 pad[0x30]; Record *first, *last, *limit; };

extern "C" void vector_pushBack_PathSequenceSpan(Record **, const Record &);
extern "C" Name Octaword_fromText(const char *);
extern "C" float atoff(const char *);
extern "C" int strcmp(const char *, const char *);
extern const char D_00708118[], D_00708128[], D_00708140[], D_00708158[];
extern const float game_pictureTime;

/* Adds a span of the sequence: the motion to play, its starting place and speed, and when it begins; frames become
 * seconds. */
extern "C" void PathSequenceReader_readSpan(Source *src, const char **attr)
{
    {
        Record entry;
        vector_pushBack_PathSequenceSpan(&src->first, entry);
    }
    Record &r = src->last[-1];
    for (; *attr; attr += 2) {
        if (!strcmp(attr[0], D_00708118))
            r.end = atoff(attr[1]) * game_pictureTime;
        else if (!strcmp(attr[0], D_00708128))
            r.name = Octaword_fromText(attr[1]);
        else if (!strcmp(attr[0], D_00708140))
            r.start = atoff(attr[1]) * game_pictureTime;
        else if (!strcmp(attr[0], D_00708158))
            r.rate = atoff(attr[1]);
    }
}
