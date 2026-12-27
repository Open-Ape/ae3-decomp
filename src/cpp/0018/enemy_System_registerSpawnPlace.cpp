#include "common.h"

/* Inferred from the table stride, line copies and token offsets. */
struct Name { s128 low, high; };
struct Record {
    u8 pad[0x54];
    s32 count, unknown;
    char (*lines)[32];
};
struct Entry {
    Name name;
    Record *record;
    u8 pad[12];
};
struct Table {
    u8 pad[0x420];
    Entry entries[64];
    s32 count;
};

extern "C" {
extern Table D_0063DD10;
/* The entries array starts at offset 0x420 in the shared table. */
extern Entry D_0063E130[64];
extern const char D_006D09D8[];
s32 enemySystem_splitWords(char *, char **, int);
void Octaword_fromText(Name *, const char *);
s32 strcmp(const char *, const char *);
char *strcpy(char *, const char *);
}

/* Stores a spawn place in the first free slot and uses the last TRAP_NAME option as its key if present. */
extern "C" void enemy_System_registerSpawnPlace(Record *data)
{
    Name key;
    char line[32];
    char *args[8];
    /* The first pass compares each command for every occupied slot.
     * The comparison result is unused in this pass. */
    for (s32 i = 0; i < 64; ++i) {
        if (D_0063DD10.entries[i].record) {
            key = D_0063DD10.entries[i].name;
            for (s32 j = 1; j < data->count; ++j) {
                strcpy(line, data->lines[j]);
                if (enemySystem_splitWords(line, args, 8) >= 2)
                    strcmp(D_006D09D8, args[0]);
            }
        }
    }
    for (s32 i = 0; i < 64; ++i) {
        if (!D_0063DD10.entries[i].record) {
            D_0063DD10.entries[i].record = data;
            for (s32 j = 1; j < data->count; ++j) {
                strcpy(line, data->lines[j]);
                if (enemySystem_splitWords(line, args, 8) >= 2 && !strcmp(D_006D09D8, args[0])) {
                    /* matching device: hold the selected entry across the name conversion. */
                    register Entry *slot asm("s0") = &D_0063E130[i];
                    asm("" : "+r"(slot));
                    Octaword_fromText(&key, args[1]);
                    slot->name.low = key.low;
                    slot->name.high = key.high;
                }
            }
            ++D_0063DD10.count;
            return;
        }
    }
}
