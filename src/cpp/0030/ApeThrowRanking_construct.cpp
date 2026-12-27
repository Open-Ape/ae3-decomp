#include "common.h"
#include "quadword_pair.h"

struct Team {
    u16 first, second;
};

struct Record {
    f32 time;
    Team team;
};

extern "C" {
extern char ApeThrowRanking_vtable[];
/* matching device: keep the two halfword reads on opposite sides of the time load. */
extern volatile Record D_00696850[5];
int sprintf(char *, const char *, ...);
void *getGameValues(void);
QuadwordPair Octaword_fromText(const char *);
s32 Variables_getNumber(void *, const QuadwordPair *);
}

static inline s32 lookup(void *table, const QuadwordPair &key)
{
    return Variables_getNumber(table, &key);
}

/* Inferred from the five numbered record and team keys and the eight-byte stride. */
struct ThrowRecords {
    void *vtbl;
    bool flag[5];
    Record records[5];

    /* matching device: name the two constructor entry points separately. */
    void initBase() asm("ApeThrowRanking_construct_base");
    void initComplete() asm("ApeThrowRanking_construct");
};

void ThrowRecords::initComplete()
{
    vtbl = ApeThrowRanking_vtable;
    for (s32 i = 0; i < 5; i++) {
        char key[32];
        union {
            s32 bits;
            f32 time;
        } value;

        sprintf(key, "apethrow_rec%d", i + 1);
        value.bits = lookup(getGameValues(), Octaword_fromText(key));
        f32 time = value.time;
        flag[i] = false;
        if (time > 0.0f) {
            sprintf(key, "apethrow_team%d", i + 1);
            u32 team = lookup(getGameValues(), Octaword_fromText(key));
            Record *base = records;
            base[i].time = time;
            records[i].team.first = team;
            records[i].team.second = team >> 16;
        } else {
            Record *base = records;
            u16 first = D_00696850[i].team.first;
            base[i].time = D_00696850[i].time;
            records[i].team.first = first;
            records[i].team.second = D_00696850[i].team.second;
        }
    }
}
