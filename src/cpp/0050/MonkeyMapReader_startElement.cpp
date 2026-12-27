#include "common.h"
#include "game/game/MonkeyMapReader.h"

struct Name { u128 a, b; Name() {} Name(const char *) throw(); };
struct Attr { void *src; s32 index; };
struct Entry { Name name; s32 value, key, id; };

extern "C" {
extern char D_006EBC90[], D_006EBC98[], D_006EBCA0[], D_006EBCA8[], D_006EBCB0[], D_006EBCB8[];
s32 strcmp(const char *, const char *);
s32 atoi(const char *);
s32 findAttribute(Attr *, const char *);
s32 MonkeyMapReader_getTrousers(MonkeyMapReader *, const char *);
s32 MonkeyMapReader_getKind(MonkeyMapReader *, const char *);
void vector_pushBack_MonkeyMapEntry(void *, const Entry &);
}

/* Keeps the name at the beginning of a stage or area and adds each monkey, with area, number, trousers colour and
 * kind, to the list. */
extern "C" void MonkeyMapReader_startElement(MonkeyMapReader *s, const char *tag, void *src)
{
    Attr attr;
    attr.src = src;
    attr.index = -1;
    if (!strcmp(tag, D_006EBC90)) {
        *(Name *)&s->name = Name((const char *)findAttribute(&attr, D_006EBC98));
    } else if (!strcmp(tag, D_006EBCA0)) {
        *(Name *)&s->unknown_30 = Name((const char *)findAttribute(&attr, D_006EBC98));
    } else if (!strcmp(tag, D_006EBCA8)) {
        s32 value = atoi((const char *)findAttribute(&attr, D_006EBCB0));
        s32 key = MonkeyMapReader_getTrousers(s, (const char *)findAttribute(&attr, D_006EBCB8));
        s32 id = MonkeyMapReader_getKind(s, (const char *)findAttribute(&attr, D_006EBCA0));
        Entry e;
        e.name = *(Name *)&s->unknown_30;
        e.value = value;
        e.key = key;
        e.id = id;
        vector_pushBack_MonkeyMapEntry((u8 *)&s->begin, e);
    }
}
