/* Which of the four password sets the game uses: from the start-up argument, from a flag, or by the week. */
#ifdef VERSION_SCPS_15096
#include "common.h"

void *memcpy(void *, const void *, u32);

typedef struct {
    u128 a, b;
} Name;

typedef struct {
    u8 stat, second, minute, hour, pad, day, month, year;
} sceCdCLOCK;

typedef struct {
    s32 unk0[8];
} Date;

extern const char *D_0063526C;
extern s32 language_current;
extern s32 D_00647920;
extern s32 D_00647924;
extern u8 D_00647928;
extern const char *D_JP_006BD440[5];

void *getGlobalValues(void);
void Octaword_fromText(Name *out, const char *text);
s32 Variables_getNumber(void *owner, Name *name);
void Variables_setNumber(void *owner, Name *name, s32 arg2);
s32 sceCdReadClock(sceCdCLOCK *clock);
void FortuneDate_construct(Date *date);
void FortuneDate_destruct(Date *date);
void FortuneDate_setDate(Date *date, s32 year, s32 month, s32 day);
s32 FortuneDate_getDayNumber(Date *date);

/* The first character of the start-up argument as a number from 0 to 3, or -1. */
s32 demo_readPasswordSetArgument(void) {
    if (D_0063526C && D_0063526C[0] >= '0' && D_0063526C[0] <= '3')
        return D_0063526C[0] - '0';
    return -1;
}

/* The set whose flag (password_type_a to password_type_d) is on, or -1. The flag is turned off again. */
s32 demo_takePasswordSetFlag(void) {
    void *flags = getGlobalValues();
    const char *names[5];
    s32 i;

    memcpy(names, D_JP_006BD440, sizeof(names));
    for (i = 0; names[i]; i++) {
        Name name;

        Octaword_fromText(&name, names[i]);
        if ((u8)Variables_getNumber(flags, &name)) {
            Name used;

            Octaword_fromText(&used, names[i]);
            Variables_setNumber(flags, &used, 0);
            return i;
        }
    }
    return -1;
}

static inline u32 fromBcd(u32 digits) {
    return (digits >> 4) * 10 + (digits & 0xF);
}

/* One of the first three sets, another one every week by the console's clock; without a clock the next one each time. */
s32 demo_getWeeklyPasswordSet(void) {
    sceCdCLOCK clock;

    if (sceCdReadClock(&clock)) {
        s32 year = fromBcd(clock.year) + 2000;
        s32 month = fromBcd(clock.month);
        s32 day = fromBcd(clock.day);
        Date date;
        s32 number;

        FortuneDate_construct(&date);
        FortuneDate_setDate(&date, year, month, day);
        number = (FortuneDate_getDayNumber(&date) - 10) / 7 % 3;
        FortuneDate_destruct(&date);
        return number;
    }
    D_00647924 = (D_00647924 + 1) % 3;
    return D_00647924;
}

/* The set in use: from the flags, else the number that is already there, else by the week. */
s32 demo_getPasswordSet(void) {
    s32 number = demo_takePasswordSetFlag();

    if (number >= 0)
        D_00647920 = number;
    if (D_00647920 < 0)
        return demo_getWeeklyPasswordSet();
    return D_00647920;
}

/* Takes the number of the start-up argument in start mode 1. */
void demo_initPasswordSet(void) {
    D_00647928 = language_current == 1;
    if (D_00647928)
        D_00647920 = demo_readPasswordSetArgument();
}
#endif
