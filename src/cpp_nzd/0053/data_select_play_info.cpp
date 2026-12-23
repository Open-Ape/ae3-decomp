// func_00530544: void <unnamed>::DataSelect::updatePlayInfo() (name from the game's own debug text at 0x006F1FD8).
// Shows what is in the saved game that is selected: the play time, the stage and the progress. It loads the saved
// game to read them and then loads the state of the game again. The names of the members are inferred.
/* matching device: -mno-check-zero-division keeps the time digit divisions unguarded. */
#include "m2c_ee_packed.h"
#include "data_select.h"

struct Name { s128 lo, hi; };
struct GZDeflator { void *m_data; int m_size; };
struct CardPanel {
    u8 pad[0x24];
    bool visible;
    u8 gap[0x1B];
    u64 value;
};
struct Stats { s32 percent, monkeys; };
struct Work {
    Stats stats;
    Name first, second, third, fourth;
};
struct Game {
    s32 jacket, lives;
    u8 pad[0xBC];
    s32 chips;
};
struct Stage { s32 frame; const char *key; };
struct StageTable { s32 pad; Stage entries[32]; };

extern "C" {
extern Game D_00649910;
extern StageTable D_006923E0;
extern f32 D_00635484;
extern char D_006F1DB0[], D_006F1CF0[], D_006F20D0[], D_006F20E0[], D_006F1FD8[];
extern char D_006F1DB8[], D_006F20E8[], D_006F20F8[], D_006F2108[], D_006F2118[];
extern char D_006F19B0[], D_006F2128[], D_006F2138[], D_006F2140[], D_006F2150[];
extern char D_006F2160[], D_006F2170[];
extern Name D_006F2010, D_006F2030, D_006F2050, D_006F2070, D_006F2090, D_006F20B0;
void func_002B44C4(CardPanel *, const char *);
void func_002B5774(TextMessage *, const char *, const char *);
s32 func_0036CC3C(void *);
u8 *func_0036EDAC(s32, const char *, const char *);
void func_0036CC44(void *, s32, u8 *, s32);
s32 func_00270144(Game *, u8 *);
void *func_002716BC();
void func_00371388(void *);
s32 func_003713E0(void *, u8 *);
void func_00221BC8(Stats *);
void func_002B450C(CardPanel *, const char *);
void func_002B4904(CardPanel *, const char *, f32);
void func_003714A0(Name *, void *, const Name &);
void func_002B592C(TextMessage *, const Name &);
void func_002B4EC4(CardPanel *, const char *, f32, f32, f32);
s32 func_003713F8(void *, const Name &);
void Octaword_fromText(Name *, const char *);
s32 strcmp(const char *, const char *);
void func_0036EDE8(void *);
s32 func_0025C8D0(const Name &, s32);
void func_0029BCF8(DataSelect *, CardPanel *, const char *, s32, s32);
}

/* matching device: reduce all four packed word comparisons to one bit. */
static inline s32 equal(s128 a, s128 b)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}
static inline bool same(const Name &a, const Name &b)
{
    return equal(a.lo, b.lo) && equal(a.hi, b.hi);
}

static inline bool empty(const Name &a)
{
    return equal(a.lo, 0) && equal(a.hi, 0);
}

/* matching device: index from the key and load the frame one word before it. */
static inline Stage *stageAt(s32 i)
{
    u8 *key = (u8 *)&D_006923E0 + 8 + i * sizeof(Stage);
    return (Stage *)(key - 4);
}

void DataSelect::updatePlayInfo()
{
    Work w;
    SaveData *save = card->slots[index].save;
    s32 length;
    u8 *data;
    if (!save->valid()) {
        length = 0;
        data = 0;
    } else {
        length = save->size;
        data = save->data;
    }
    if (!data) {
        base->value = 0;
        func_002B44C4(base, D_006F1DB0);
        main->visible = false;
        survival->visible = false;
        func_002B5774(&label, D_006F1CF0, D_006F20D0);
        return;
    }
    s32 size = func_0036CC3C(data);
    u8 *work = func_0036EDAC(size, D_006F20E0, D_006F1FD8);
    func_0036CC44(data, length, work, size);
    s32 offset = func_00270144(&D_00649910, work);
    func_00371388(func_002716BC());
    func_003713E0(func_002716BC(), work + offset);
    func_00221BC8(&w.stats);
    func_002B450C(base, D_006F1DB0);
    f32 value = !D_00649910.jacket ? 0.0f : 1.0f;
    func_002B4904(base, D_006F1DB0, value);
    Name *key = &w.second;
    Name *result = &w.first;
    void *table = func_002716BC();
    key->hi = D_006F2010.hi;
    key->lo = D_006F2010.lo;
    func_003714A0(result, table, *key);
    func_002B592C(&label, w.first);
    func_002B4EC4(base, D_006F1DB8, 1.0f, 1.0f, 1.0f);
    table = func_002716BC();
    w.second = D_006F2030;
    s32 time = (s32)(func_003713F8(table, w.second) / (D_00635484 * 60.0f));
    if (time == 0)
        ++time;
    if (time >= 6000)
        time = 5999;
    s32 hours = time / 60;
    s32 minutes = time % 60;
    s32 m1 = minutes / 10;
    s32 h1 = hours / 10;
    s32 h2 = hours % 10;
    s32 m2 = minutes % 10;
    table = func_002716BC();
    w.first = D_006F2050;
    func_003714A0(&w.second, table, w.first);
    w.first = D_006F2070;
    if (same(w.second, w.first)) {
#ifndef VERSION_SCPS_15096
        /* matching device: keep separate constants for the mode and panel flags. */
        register bool one asm("t7") = true;
        asm("" : "+r"(one));
        isSurvival = one;
#endif
        main->visible = false;
        survival->visible = true;
        func_002B4904(survival, D_006F20E8, h1);
        func_002B4904(survival, D_006F20F8, h2);
        func_002B4904(survival, D_006F2108, m1);
        func_002B4904(survival, D_006F2118, m2);
        Name *stageKey = &w.fourth;
        Name *stageName = &w.third;
        table = func_002716BC();
        *stageKey = D_006F2090;
        func_003714A0(stageName, table, *stageKey);
        if (empty(w.third)) {
            Octaword_fromText(&w.fourth, D_006F19B0);
            w.third = w.fourth;
        }
        for (s32 i = 0; i < 32; i++) {
            Stage *stage = stageAt(i);
            if (!strcmp(stage->key, (char *)&w.third)) {
                func_002B4904(survival, D_006F2128, stage->frame);
                break;
            }
        }
        percent = 0;
    } else {
#ifndef VERSION_SCPS_15096
        isSurvival = false;
#endif
        w.fourth = D_006F20B0;
        if (func_0025C8D0(w.fourth, 0)) {
            Octaword_fromText(&w.third, D_006F19B0);
            w.second = w.third;
        }
        main->visible = true;
        survival->visible = false;
        for (s32 i = 0; i < 32; i++) {
            Stage *stage = stageAt(i);
            if (!strcmp(stage->key, (char *)&w.second)) {
                func_002B4904(main, D_006F2128, stage->frame);
                break;
            }
        }
        func_002B4904(main, D_006F20E8, h1);
        func_002B4904(main, D_006F20F8, h2);
        func_002B4904(main, D_006F2108, m1);
        func_002B4904(main, D_006F2118, m2);
        percent = w.stats.percent;
        func_0029BCF8(this, main, D_006F2138, 3, w.stats.percent);
        func_0029BCF8(this, main, D_006F2140, 3, w.stats.monkeys);
        s32 lives = D_00649910.lives;
        func_0029BCF8(this, main, D_006F2150, 3, lives);
        func_0029BCF8(this, main, D_006F2160, 4, D_00649910.chips);
        func_002B4904(main, D_006F2170, !D_00649910.jacket ? 0.0f : 1.0f);
    }
    func_0036EDE8(work);
    McAccess *card = this->card;
    s32 originalSize = card->backup->m_size;
    void *originalData = card->backup->m_data;
    func_0036CC44(originalData, originalSize, card->work, 0x10000);
    s32 originalOffset = func_00270144(&D_00649910, card->work);
    func_00371388(func_002716BC());
    func_003713E0(func_002716BC(), card->work + originalOffset);
}
