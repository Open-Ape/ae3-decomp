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
extern s32 D_006354CC;
extern s32 D_00647920;
extern s32 D_00647924;
extern u8 D_00647928;
extern const char *D_JP_006BD440[5];

void *func_00271668(void);
void Octaword_fromText(Name *out, const char *text);
s32 func_003713F8(void *owner, Name *name);
void func_00371424(void *owner, Name *name, s32 arg2);
s32 sceCdReadClock(sceCdCLOCK *clock);
void func_001F792C(Date *date);
void func_001F7964(Date *date);
void func_001F7A90(Date *date, s32 year, s32 month, s32 day);
s32 func_001F7B28(Date *date);

/* The first character of the start-up argument as a number from 0 to 3, or -1. */
s32 func_JP_00203564(void) {
    if (D_0063526C && D_0063526C[0] >= '0' && D_0063526C[0] <= '3')
        return D_0063526C[0] - '0';
    return -1;
}

/* The set whose flag (password_type_a to password_type_d) is on, or -1. The flag is turned off again. */
s32 func_JP_0020359C(void) {
    void *flags = func_00271668();
    const char *names[5];
    s32 i;

    memcpy(names, D_JP_006BD440, sizeof(names));
    for (i = 0; names[i]; i++) {
        Name name;

        Octaword_fromText(&name, names[i]);
        if ((u8)func_003713F8(flags, &name)) {
            Name used;

            Octaword_fromText(&used, names[i]);
            func_00371424(flags, &used, 0);
            return i;
        }
    }
    return -1;
}

static inline u32 fromBcd(u32 digits) {
    return (digits >> 4) * 10 + (digits & 0xF);
}

/* One of the first three sets, another one every week by the console's clock; without a clock the next one each time. */
s32 func_JP_00203674(void) {
    sceCdCLOCK clock;

    if (sceCdReadClock(&clock)) {
        s32 year = fromBcd(clock.year) + 2000;
        s32 month = fromBcd(clock.month);
        s32 day = fromBcd(clock.day);
        Date date;
        s32 number;

        func_001F792C(&date);
        func_001F7A90(&date, year, month, day);
        number = (func_001F7B28(&date) - 10) / 7 % 3;
        func_001F7964(&date);
        return number;
    }
    D_00647924 = (D_00647924 + 1) % 3;
    return D_00647924;
}

/* The set in use: from the flags, else the number that is already there, else by the week. */
s32 func_JP_0020376C(void) {
    s32 number = func_JP_0020359C();

    if (number >= 0)
        D_00647920 = number;
    if (D_00647920 < 0)
        return func_JP_00203674();
    return D_00647920;
}

/* Takes the number of the start-up argument in start mode 1. */
void func_JP_002037B0(void) {
    D_00647928 = D_006354CC == 1;
    if (D_00647928)
        D_00647920 = func_JP_00203564();
}
#endif
