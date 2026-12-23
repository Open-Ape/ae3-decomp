#include "common.h"

typedef int Words __attribute__((vector_size(16)));
struct Name {
    s128 lo, hi;
    static inline s32 IsZero(s128 part)
    {
        Words eq = __builtin_mips5900_pceqw((Words)part, (Words)(s128)0);
        s32 flag;
        /* matching device: reduce the four equality lanes to one flag. */
        asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(eq));
        return flag;
    }
    bool empty() const { return IsZero(lo) && IsZero(hi); }
};
struct Table;

/* Layout inferred from the saved option keys and the player restore calls. */
struct Options {
    Name soundOutput, listenPoint;
    s128 screenOffset;
    s32 brightness, musicVolume, effectsVolume;
    u8 ruby, subtitles, vibration, quickCostume, quickMecha, reverseY, wideScreen;
};
struct Player {
    u8 pad[8];
    f32 field08;
    u8 padC[8];
    f32 field14;
    u8 pad18[0xC4 - 0x18];
    s32 fieldC4;
};
struct Snapshot {
    s32 mode;
    f32 field04, field08;
    s32 values[3], count;
    u8 *data;
    s32 items[13];
};
struct Backup {
    void *handle;
    Snapshot *snapshot;
};
struct Frame {
    Name state, first, second, costume, key;
    Options saved;
};

extern "C" {
extern s8 D_0072D470;
extern Backup D_0072D468;
extern Player D_00649910;
extern const char D_006ED440[], D_006ED450[], D_006ED4C0[], D_006ED4C8[];
extern const char D_006ED4E0[], D_006ED4F0[], D_006ED500[];
extern const Name D_006ED480, D_006ED4A0;
extern const char D_006ED2B8[], D_006ED2C8[], D_006ED2D8[], D_006ED2E8[];
extern const char D_006ED300[], D_006ED318[], D_006ED338[], D_006ED348[];
extern const char D_006ED358[], D_006ED370[], D_006ED388[], D_006ED3A0[], D_006ED3B0[];
extern const char D_006ED400[];
Table *func_002716BC();
Table *func_00271710();
void Octaword_fromText(Name *, const char *);
s32 func_003713F8(Table *, const Name &);
void func_003714A0(Name *, Table *, const Name &);
void func_003714F4(Table *, const Name &, const Name &);
void func_00371424(Table *, const Name &, s32);
void func_0026FAE8(Player *, s32, s32);
void func_00518060(Snapshot *, Player *);
void func_005180B8(Snapshot *, Player *);
void func_0026FAC0(Player *, s32);
void _ZdaPv(void *);
void _ZdlPv(void *);
void func_00518128(Options *, Table *);
void func_00518778(Name *, Table *);
void _ZN16PlayStatusBackup8_restoreEb(void *, bool);
}

static inline s32 SavedBit(s32 flag) { return (u32)flag & 1U; }

static inline void Enable(Table *table, const Name &name)
{
    /* matching device: stage the enable flag in a2 before moving the table argument. */
    register s32 enabled asm("a2") = 1;
    func_00371424(table, name, enabled);
}

static inline bool BasicMode(const Snapshot *snapshot)
{
    return (u32)snapshot->mode - 1U < 2U;
}

static inline bool IsStolen(Table *current, Frame &frame)
{
    return (Octaword_fromText(&frame.first, D_006ED440), func_003713F8(current, frame.first) >= 0) ||
           (Octaword_fromText(&frame.second, D_006ED450), func_003713F8(current, frame.second) >= 0);
}

static inline bool IsLost(Table *current, Frame &frame)
{
    return (Octaword_fromText(&frame.first, D_006ED4E0),
            func_003714A0(&frame.second, current, frame.first), !frame.second.empty()) ||
           (Octaword_fromText(&frame.key, D_006ED4F0),
            func_003714A0(&frame.costume, current, frame.key), !frame.costume.empty());
}

/* matching device: -fno-strength-reduce -fforce-addr preserve the indexed snapshot load. */
extern "C" void func_00270DA8()
{
    Frame frame;
    if (!D_0072D470) {
        D_0072D470 = 1;
        D_0072D468.handle = 0;
        D_0072D468.snapshot = 0;
    }
    Backup *backup = &D_0072D468;
    Table *table = func_002716BC();
    Table *current = func_00271710();
    if (IsStolen(current, frame)) {
        Octaword_fromText(&frame.state, D_006ED4C0);
    } else {
        if (IsLost(current, frame))
            Octaword_fromText(&frame.state, D_006ED500);
        else {
            frame.state.lo = 0;
            frame.state.hi = 0;
        }
    }
    Octaword_fromText(&frame.key, D_006ED4C8);
    func_003714F4(table, frame.key, frame.state);
    Snapshot *snapshot = backup->snapshot;
    if (snapshot) {
        Player *player = &D_00649910;
        player->field08 = snapshot->field04;
        player->field14 = snapshot->field08;
        Player *target = player;
        /* matching device: preserve the player base separately across all three calls. */
        asm("" : "+r"(target));
        for (s32 i = 0; i < 3; ++i)
            func_0026FAE8(target, i, snapshot->values[i]);
        if (BasicMode(snapshot))
            func_00518060(snapshot, player);
        else {
            s32 old = player->fieldC4;
            func_005180B8(snapshot, player);
            func_0026FAC0(player, old);
        }
        Snapshot *old = backup->snapshot;
        if (old) {
            if (old->data)
                _ZdaPv(old->data);
            _ZdlPv(old);
        }
        backup->snapshot = 0;
    }
    current = func_00271710();
    frame.key = D_006ED480;
    if (func_003713F8(current, frame.key) != 4)
        return;

    Options &saved = frame.saved;
    func_00518128(&saved, table);
#ifndef VERSION_SCPS_15096
    Octaword_fromText(&frame.costume, D_006ED400);
    s32 type = func_003713F8(table, frame.costume);
#endif
    func_00518778(&frame.costume, table);
    _ZN16PlayStatusBackup8_restoreEb(backup->handle, true);
    if (!frame.costume.empty()) {
        Enable(table, frame.costume);
        frame.second = D_006ED4A0;
        Enable(table, frame.second);
    }
    Name &key = frame.second;
    Name &value = frame.first;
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
    Octaword_fromText(&key, D_006ED3B0);
    func_00371424(table, key, saved.brightness);
#ifndef VERSION_SCPS_15096
    Octaword_fromText(&key, D_006ED400);
    func_00371424(table, key, type);
#endif
}
