/* Clears the settings table but keeps the options, the first name and the eight numbered flags. */
#include "common.h"

struct Name { u128 lo, hi; };
struct Table;

/* Field order inferred from the option keys restored after the reset. */
struct Options {
    Name soundOutput, listenPoint;
    u128 screenOffset;
    s32 brightness, musicVolume, effectsVolume;
    u8 ruby, subtitles, vibration, quickCostume, quickMecha, reverseY, wideScreen;
};

extern "C" {
void func_00518128(Options *, Table *);
void func_00371388(Table *);
/* matching device: the hidden result pointer is written out, so the name is built in place. */
void func_0035AB88(Name *, const char *);
s32 func_003713F8(Table *, const Name &);
void func_00371424(Table *, const Name &, s32);
void func_003714A0(Name *, Table *, const Name &);
void func_003714F4(Table *, const Name &, const Name &);
s32 snprintf(char *, u32, const char *, ...);
extern const char D_006ED2B8[], D_006ED2C8[], D_006ED2D8[], D_006ED2E8[];
extern const char D_006ED300[], D_006ED318[], D_006ED338[], D_006ED348[];
extern const char D_006ED358[], D_006ED370[], D_006ED388[], D_006ED3A0[], D_006ED3B0[];
extern const char D_006ED3F0[], D_006ED400[], D_006ED5D0[];
extern const Name D_006ED590, D_006ED5B0;
}

static inline s32 savedBit(s32 flag) { return (u32)flag & 1U; }

extern "C" void func_0051840C(Table *table)
{
    Options saved;
    Name stage, key;
    char secret[8][32];
    u8 found[8];
    Name value;
    func_00518128(&saved, table);
    func_0035AB88(&key, D_006ED3F0);
    func_003714A0(&stage, table, key);
    func_0035AB88(&key, D_006ED400);
    s32 costume = func_003713F8(table, key);
    for (s32 i = 0; i < 8; i++) {
        snprintf(secret[i], 32, D_006ED5D0, i);
        func_0035AB88(&key, secret[i]);
        found[i] = func_003713F8(table, key);
    }
    func_00371388(table);

    func_0035AB88(&key, D_006ED2B8);
    func_00371424(table, key, savedBit(saved.ruby));
    func_0035AB88(&key, D_006ED2C8);
    func_00371424(table, key, savedBit(saved.subtitles));
    func_0035AB88(&key, D_006ED2D8);
    func_00371424(table, key, savedBit(saved.vibration));
    func_0035AB88(&key, D_006ED2E8);
    func_00371424(table, key, savedBit(saved.quickCostume));
    func_0035AB88(&key, D_006ED300);
    func_00371424(table, key, savedBit(saved.quickMecha));
    func_0035AB88(&key, D_006ED318);
    func_003714F4(table, key, saved.soundOutput);
    func_0035AB88(&key, D_006ED338);
    func_00371424(table, key, saved.musicVolume);
    func_0035AB88(&key, D_006ED348);
    func_00371424(table, key, saved.effectsVolume);
    func_0035AB88(&key, D_006ED358);
    func_003714F4(table, key, saved.listenPoint);
    func_0035AB88(&key, D_006ED370);
    func_00371424(table, key, savedBit(saved.reverseY));
    func_0035AB88(&key, D_006ED388);
    func_00371424(table, key, savedBit(saved.wideScreen));
    func_0035AB88(&key, D_006ED3A0);
    value.hi = 0;
    value.lo = saved.screenOffset;
    func_003714F4(table, key, value);
    func_0035AB88(&value, D_006ED3B0);
    func_00371424(table, value, saved.brightness);
    value = D_006ED590;
    func_003714F4(table, value, stage);
    value = D_006ED5B0;
    func_00371424(table, value, costume);
    for (s32 i = 0; i < 8; i++) {
        func_0035AB88(&value, secret[i]);
        func_00371424(table, value, savedBit(found[i]));
    }
}
