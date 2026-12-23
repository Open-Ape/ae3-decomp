#include "common.h"

struct Name { s128 lo, hi; };
struct Table;

/* Field order inferred from the option keys restored after a reset. */
struct Options {
    Name soundOutput, listenPoint;
    s128 screenOffset;
    s32 brightness, musicVolume, effectsVolume;
    u8 ruby, subtitles, vibration, quickCostume, quickMecha, reverseY, wideScreen;
};
struct Registry {
    void *slots[16];
    s32 count;
};

extern "C" {
Table *func_002716BC();
Table *func_00271710();
Table *func_00271668();
void func_0026FB54(void *);
void func_00518128(Options *, Table *);
void func_00371388(Table *);
void Octaword_fromText(Name *, const char *);
void func_00371424(Table *, const Name &, s32);
void func_003714F4(Table *, const Name &, const Name &);
void func_00517E14(void **, void **, void **);
void func_00518328(void *);
void _ZdlPv(void *);
extern u8 D_00649910[];
extern s8 D_0072D478;
extern Registry D_00772670;
extern const char D_006ED2B8[], D_006ED2C8[], D_006ED2D8[], D_006ED2E8[];
extern const char D_006ED300[], D_006ED318[], D_006ED338[], D_006ED348[];
extern const char D_006ED358[], D_006ED370[], D_006ED388[], D_006ED3A0[], D_006ED3B0[];
extern const char D_006ED3F0[], D_006ED400[], D_006ED418[];
extern const Name D_006ED3D0;
}

static inline s32 SavedBit(s32 flag) { return (u32)flag & 1U; }

/* matching device: -fno-strict-aliasing keeps the empty slot store ahead of the registry address. */
extern "C" void func_002707C8()
{
    Options saved;
    Name key, value;
    void *empty;
    Table *table = func_002716BC();
    func_0026FB54(D_00649910);
    func_00518128(&saved, table);
    func_00371388(table);

    Octaword_fromText(&key, D_006ED2B8);
    func_00371424(table, key, SavedBit(saved.ruby));
    Octaword_fromText(&key, D_006ED2C8);
    func_00371424(table, key, SavedBit(saved.subtitles));
    Octaword_fromText(&key, D_006ED2D8);
    func_00371424(table, key, SavedBit(saved.vibration));
    Octaword_fromText(&key, D_006ED2E8);
    func_00371424(table, key, SavedBit(saved.quickCostume));
    Octaword_fromText(&key, D_006ED300);
    func_00371424(table, key, SavedBit(saved.quickMecha));
    Octaword_fromText(&key, D_006ED318);
    func_003714F4(table, key, saved.soundOutput);
    Octaword_fromText(&key, D_006ED338);
    func_00371424(table, key, saved.musicVolume);
    Octaword_fromText(&key, D_006ED348);
    func_00371424(table, key, saved.effectsVolume);
    Octaword_fromText(&key, D_006ED358);
    func_003714F4(table, key, saved.listenPoint);
    Octaword_fromText(&key, D_006ED370);
    func_00371424(table, key, SavedBit(saved.reverseY));
    Octaword_fromText(&key, D_006ED388);
    func_00371424(table, key, SavedBit(saved.wideScreen));
    Octaword_fromText(&key, D_006ED3A0);
    value.hi = 0;
    value.lo = saved.screenOffset;
    func_003714F4(table, key, value);
    Octaword_fromText(&value, D_006ED3B0);
    s32 level = saved.brightness;
    func_00371424(table, value, level);
    func_00371388(func_00271710());

    if (!D_0072D478) {
        empty = 0;
        D_00772670.count = 0;
        func_00517E14(D_00772670.slots, D_00772670.slots + 16, &empty);
        D_0072D478 = 1;
    }
    Registry *registry = &D_00772670;
    for (void **slot = registry->slots; slot != registry->slots + 16 && *slot; ++slot) {
        void *obj = *slot;
        if (obj) {
            func_00518328(obj);
            _ZdlPv(obj);
        }
        *slot = 0;
    }
    registry->count = 0;

    Octaword_fromText(&value, D_006ED3F0);
    key = D_006ED3D0;
    func_003714F4(table, value, key);
    Octaword_fromText(&value, D_006ED400);
    func_00371424(table, value, 1);
    Table *game = func_00271668();
    Octaword_fromText(&value, D_006ED418);
    func_00371424(game, value, 1);
}
