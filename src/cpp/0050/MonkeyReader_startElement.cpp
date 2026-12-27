/* Reads the attributes of one "m" element into a record and appends it to the table. */
#include "common.h"

struct Name { u128 lo, hi; };

/* One record of the table, 0x70 bytes. Names are inferred from the attribute names. */
struct Spawn {
    Name anim;
    Name ability;
    s32 index, alert, speed, aggression, mad, color;
    s32 birthFirst, birthLast;
    bool charm;
};

struct SpawnReader {
    u8 pad00[8];
    bool forward;
    u8 spawns[1]; /* deque of Spawn at +0xC */
};

extern "C" {
extern const char D_006EBAD0[], D_006EBAD8[], D_006EBAE0[], D_006EBAE8[], D_006EBAF0[], D_006EBAF8[];
extern const char D_006EBB00[], D_006EBB08[], D_006EBB10[], D_006EBB18[], D_006EBB20[], D_006EBB28[], D_006EBB30[];
s32 strcmp(const char *, const char *);
s32 atoi(const char *);
long strtol(const char *, char **, s32);
Name Octaword_fromText(const char *);
s32 MonkeyReader_getTrousers(void *, const char *);
void monkeyList_push_back(void *, const Spawn &);
}

extern "C" void MonkeyReader_startElement(SpawnReader *self, const char *tag, const char **fields)
{
    if (!strcmp(tag, D_006EBAD0)) {
        Spawn spawn;
        for (s32 i = 0; fields[i]; i += 2) {
            const char *key = fields[i];
            const char *value = fields[i + 1];
            if (!strcmp(key, D_006EBAD8)) {
                spawn.index = atoi(value);
            } else if (!strcmp(key, D_006EBAE0)) {
                spawn.alert = atoi(value);
            } else if (!strcmp(key, D_006EBAE8)) {
                spawn.speed = atoi(value);
            } else if (!strcmp(key, D_006EBAF0)) {
                spawn.aggression = atoi(value);
            } else if (!strcmp(key, D_006EBAF8)) {
                spawn.mad = atoi(value);
            } else if (!strcmp(key, D_006EBB00)) {
                spawn.color = MonkeyReader_getTrousers(self, value);
            } else if (!strcmp(key, D_006EBB08)) {
                spawn.ability = Octaword_fromText(value);
            } else if (!strcmp(key, D_006EBB10)) {
                char *end;
                spawn.birthFirst = strtol(value, &end, 10);
                spawn.birthLast = atoi(end + 1);
            } else if (!strcmp(key, D_006EBB18)) {
                spawn.charm = !strcmp(value, D_006EBB20);
            } else if (self->forward) {
                if (!strcmp(key, D_006EBB30))
                    spawn.anim = Octaword_fromText(value);
            } else {
                if (!strcmp(key, D_006EBB28))
                    spawn.anim = Octaword_fromText(value);
            }
        }
        monkeyList_push_back((u8 *)self + 0xC, spawn);
    }
}
