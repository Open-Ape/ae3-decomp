/* matching device: -fno-exceptions, so that the last register save fills the first call delay slot. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of float words with the EE instruction. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Name {
    s128 lo, hi;
};

struct Rect {
    f32 x, y, z, w;
};

struct State {
    u8 pad0[0x3B8];
    s32 index;
};

struct Item {
    u8 pad0[0x44];
    s32 stat[4];
    s32 slot;
    s32 width, height;
    bool hidden;
};

struct Gauge {
    s32 group;
    f32 limit, frame;
};

struct Fade {
    s32 group, slot;
    s32 unk8;
    f32 scale;
};

struct Card {
    s32 group, slot;
    s32 unk8;
    s32 hiddenSlot;
    bool hidden;
    s32 count;
    f32 frame;
    s32 unk1C;
    s32 iconGroup;
    f32 iconFrame;
};

struct Label {
    s32 group;
    s32 unk4;
    f32 time, speed;
    bool done;
};

struct Columns {
    s32 pad0[20];
    s32 value[5];
    s32 pad64[7];
    s32 slot[5];
};

struct Stats {
    s32 group;
    u8 pad4[0x6C];
    bool tail[20];
    f32 *speeds() { return (f32 *)((u8 *)this + 0x68); }

    /* The two integer columns are addressed from the first word after the group. */
    Columns *columns() { return (Columns *)pad4; }
};

extern "C" {
void func_0038D9CC(s32, s32);
void func_0038DAC8(s32, s32, u32);
void func_0038DBF8(s32, f32, u8);
void func_0038DC78(s32, s32, s32, f32);
s32 func_0038E4BC(s32, const char *);
void func_0038EBB8(s32, f32, f32);
void func_0038EFC8(s32, f32);
void func_0038F5D4(s32, s32, f32);
void func_0038BE60(void *, void (*)(void));
/* matching device: the first argument is passed although the definition ignores it. */
f32 func_0038BEB0(void *, f32, f32, f32);
State *func_0029C9BC(void *);
s32 func_001E8BE8(const char *, const char *, const Name *);
s32 func_001E8D68(const char *, const Rect *);
void *func_003704E8(s32);
void func_001E744C(void *, s32);
void func_001E7510(void *, v4si);
void func_001E7708(void *, v4si);
Item *func_0025C298(s32, s32);
s32 func_0025BA90(Item *);
void func_0037093C(Rect *, s32, s32);
s32 sprintf(char *, const char *, ...);
void func_0029CA0C(void);
void func_005362E4(Card *, s32);
void func_00536344(Card *);
void func_005363A0(Label *);
void func_005366C8(Stats *, s32, s32);
void func_00536760(Stats *);

extern u8 D_00692560[], D_00692570[];
extern bool D_00692564;
extern s32 D_00692590, D_00692598, D_006925A0;
extern Gauge *D_006925A4;
extern Fade *D_006925A8;
extern Card *D_006925AC;
extern Label *D_006925B0;
extern Stats *D_006925B4;
extern s32 D_0064968C;
extern f32 D_0073FE48;
extern const Name D_006F2E90, D_006F2EB0;
}

extern "C" void func_0029CB74(void)
{
    State *state = func_0029C9BC(D_00692570);
    if (!D_00692564) {
        char text[32];
        Name key;
        Name *k = &key;
        Rect rect;
        D_0073FE48 = 0.0f;
        sprintf(text, "ape_name%d", state->index);
        key = D_006F2E90;
        D_00692590 = func_001E8BE8("monkeytext", text, k);
        func_001E744C(func_003704E8(D_00692590), 1);
        func_001E7510(func_003704E8(D_00692590), Vec4(0.15f, 0.1f, 0.0f, 0.0f));
        func_001E7708(func_003704E8(D_00692590), Vec4(0.86f, 0.86f, 1.0f, 1.0f));

        sprintf(text, "ape_note%d", state->index);
        key = D_006F2EB0;
        D_00692598 = func_001E8BE8("monkeytext", text, k);
        func_001E744C(func_003704E8(D_00692598), 1);
        func_001E7510(func_003704E8(D_00692598), Vec4(0.16f, 0.86f, 0.0f, 0.0f));
        func_001E7708(func_003704E8(D_00692598), Vec4(0.86f, 0.86f, 1.0f, 1.0f));

        s32 table = D_0064968C;
        /* matching device: keep the key address live here, so that it takes the last saved register
         * and the shared text and pointer addresses are formed again at each use. */
        asm("" : "+r"(table) : "r"(k));
        Item *item = func_0025C298(table, func_0029C9BC(D_00692570)->index);
        func_005366C8(D_006925B4, 0, item->stat[0]);
        func_005366C8(D_006925B4, 1, item->stat[1]);
        func_005366C8(D_006925B4, 2, item->stat[2]);
        func_005366C8(D_006925B4, 3, item->stat[3]);
        func_005362E4(D_006925AC, item->slot);
        D_006925AC->hidden = item->hidden;
        func_0037093C(&rect, item->width, item->height);
        D_006925A0 = func_001E8D68("monkeytext", &rect);
        func_001E744C(func_003704E8(D_006925A0), 1);
        func_001E7510(func_003704E8(D_006925A0), Vec4(0.74f, 0.23f, 0.0f, 0.0f));
        func_001E7708(func_003704E8(D_006925A0), Vec4(0.6f, 0.6f, 1.0f, 1.0f));

        Label *label = D_006925B0;
        s32 power = func_0025BA90(item);
        func_0038F5D4(label->group, func_0038E4BC(label->group, "kougeki_spec"), power);
        D_006925B0->time = 0.0f;
        D_006925B0->speed = 0.24f;
        D_006925B0->done = false;
        Stats *stats = D_006925B4;
        for (s32 i = 0; i < 5; i++) {
            stats->columns()->value[i] = 0;
            stats->speeds()[i] = 0.24f;
            stats->tail[12 + i] = false;
            stats->columns()->slot[i] = i + 4;
        }
        D_00692564 = true;
    }

    if (D_0073FE48 >= 1.0f)
        func_0038BE60(D_00692560, func_0029CA0C);

    func_0038DBF8(D_006925A4->group, D_0073FE48, 0);
    Gauge *gauge = D_006925A4;
    func_0038D9CC(gauge->group, 8);
    func_0038EFC8(gauge->group, gauge->frame);
    if (D_006925A4->limit <= D_006925A4->frame)
        D_006925A4->frame = 0.0f;
    else
        D_006925A4->frame += 1.0f;

    {
        f32 alpha = D_0073FE48;
        Fade *fade = D_006925A8;
        func_0038DBF8(fade->group, alpha, 0);
        func_0038DC78(fade->group, fade->slot, 0, alpha * fade->scale);
    }
    {
        f32 alpha = D_0073FE48;
        Fade *fade = D_006925A8;
        func_0038D9CC(fade->group, 8);
        func_0038EBB8(fade->group, alpha * 0.4f + -0.4f, 0.0f);
    }
    func_0038DBF8(D_006925AC->group, D_0073FE48, 0);
    Card *card = D_006925AC;
    func_0038D9CC(card->group, 8);
    func_0038EFC8(card->group, card->frame);
    func_0038F5D4(card->group, card->slot, card->count);
    if (!card->hidden)
        func_0038DAC8(card->group, card->hiddenSlot, 12);
    func_0038D9CC(card->iconGroup, 8);
    func_0038EFC8(card->iconGroup, card->iconFrame);
    func_00536344(D_006925AC);
    func_0038DBF8(D_006925B0->group, D_0073FE48, 0);
    func_005363A0(D_006925B0);
    func_0038DBF8(D_006925B4->group, D_0073FE48, 0);
    func_00536760(D_006925B4);
    D_0073FE48 = func_0038BEB0(D_00692560, D_0073FE48, 0.16f, 1.0f);
}
