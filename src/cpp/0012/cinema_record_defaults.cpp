#include "common.h"

/* Two quadwords holding a name of up to 31 characters. */
struct Name {
    u128 lo;
    u128 hi;
    Name() {}
    Name(const Name &other) : lo(other.lo), hi(other.hi) {}
};

struct Record {
    u8 kind;
    s8 mark;
    s8 unk2;
    s8 empty;
    char title[0x40];
    char player[0x20];
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s8 unk6C;
    s8 unk6D;
    s8 unk6E;
    s8 number;
    s8 unk70;
    s8 unk71;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s8 unk7A;
    s8 phase;
    s8 unk7C[10];
    char unk86[0x7A];
};

struct RecordTable {
    s8 unk0;
    s8 unk1;
    s32 count;
    s32 cursor;
    Record *records;
    Record *scratch;
};

extern "C" {
extern void *D_006A5AA8;
extern const Name D_006C7640;
extern const Name D_006C7660;
extern char D_0072F378[];

/* matching device: the caller passes an argument that the definition does not use. */
s32 studioKeeper_pickRandomSet(void *);
/* matching device: the definition has pointer types for the last three arguments. */
void text_copy(const char *, const char *, char *, s32);
void *getGameValues();
/* matching device: the key is passed by value, so that the caller makes the stack copy; the definitions take its
 * address. */
s32 Variables_getNumber(void *, Name);
Name Variables_getText(void *, Name);
int sprintf(char *, const char *, ...);
void FilmList_resetFilm(RecordTable *table, s32 index);
}

/* The records are 0x100 bytes apart. */
static inline Record *record_at(RecordTable *table, s32 offset) {
    return (Record *)(offset + (s32)table->records);
}

/* matching device: the text fields add the offset to the table base, the other fields the reverse. */
static inline Record *text_record_at(RecordTable *table, s32 offset) {
    return (Record *)((s32)table->records + offset);
}

static inline s32 number_is_free(RecordTable *table, s32 slot) {
    s32 free = 1;
    s32 count = table->count;

    for (s32 i = 0; i < count; i++) {
        if (slot + 10 == table->records[i].number) {
            free = 0;
        }
    }
    return free;
}

/* Fills one record with its default values and gives it the first free number from 10 to 29. */
void FilmList_resetFilm(RecordTable *table, s32 index) {
    s32 offset = index * (s32)sizeof(Record);
    s32 rest;
    void *owner;

    /* matching device: keep a second copy of the record offset for the fields after the first call. */
    __asm__("" : "=r"(rest) : "0"(offset));
    record_at(table, offset)->kind = 0x73;
    record_at(table, offset)->mark = '0';
    record_at(table, offset)->unk2 = 5;
    record_at(table, offset)->empty = 1;
    record_at(table, offset)->title[0] = 0;
    record_at(table, offset)->player[0] = 0;
    record_at(table, offset)->unk64 = -1;
    record_at(table, offset)->unk66 = -1;
    record_at(table, offset)->unk68 = -1;
    record_at(table, offset)->unk6A = -1;
    record_at(table, offset)->number = 10;
    record_at(table, offset)->unk6C = 0;
    record_at(table, offset)->unk6D = 0;
    record_at(table, offset)->unk6E = 0;
    /* matching device: load the argument before the record address. */
    owner = D_006A5AA8;
    record_at(table, offset)->unk70 = studioKeeper_pickRandomSet(owner);
    record_at(table, rest)->unk71 = 0;
    record_at(table, rest)->unk72 = -1;
    record_at(table, rest)->unk74 = -1;
    record_at(table, rest)->unk76 = -1;
    record_at(table, rest)->unk78 = -1;
    record_at(table, rest)->unk7A = -1;
    void *names = getGameValues();
    if (Variables_getNumber(names, D_006C7640) == 2) {
        record_at(table, rest)->phase = 3;
    } else {
        record_at(table, rest)->phase = 0;
    }
    record_at(table, rest)->unk7C[0] = 0;
    record_at(table, rest)->unk7C[1] = 0;
    record_at(table, rest)->unk7C[2] = 0;
    record_at(table, rest)->unk7C[3] = 0;
    record_at(table, rest)->unk7C[4] = 0;
    record_at(table, rest)->unk7C[5] = 0;
    record_at(table, rest)->unk7C[6] = 0;
    record_at(table, rest)->unk7C[7] = 0;
    record_at(table, rest)->unk7C[8] = 0;
    record_at(table, rest)->unk7C[9] = 0;
#ifdef VERSION_SCPS_15096
    /* "Atarashii sakuhin" (new work). */
    sprintf(text_record_at(table, rest)->title, "\xe3\x81\x82\xe3\x81\x9f\xe3\x82\x89\xe3\x81\x97\xe3\x81\x84\xe4\xbd\x9c\xe5\x93\x81");
#else
    sprintf(text_record_at(table, rest)->title, "cinema_add_001");
    text_copy("cinema_text", "cinema_add_001", D_0072F378, 0x40);
    sprintf(text_record_at(table, rest)->title, D_0072F378);
#endif
    {
        Name player = Variables_getText(getGameValues(), D_006C7660);
        sprintf(text_record_at(table, rest)->player, (const char *)&player);
    }
    for (s32 i = 0; i < 20; i++) {
        if (number_is_free(table, i)) {
            record_at(table, rest)->number = i + 10;
            break;
        }
    }
}
