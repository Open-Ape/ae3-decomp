/* matching device: -fforce-addr keeps constant and slot addresses in registers. */
#include "common.h"

/* Setting names and their values occupy two quadwords. */
struct Name {
    s128 words[2];
    Name() {}
    Name(const Name &o) { words[0] = o.words[0]; words[1] = o.words[1]; }
};

/* Option rows and their highlight timers are inferred from the setting names. */
struct Arrows { f32 left, right; };
struct OptionMenu {
    u8 pad0[0x48];
    s32 rows[8];
    u8 pad68[0x10];
    f32 unk78;
    u8 pad7C[4];
    f32 unk80;
    u8 pad84[4];
    s32 unk88, unk8C;
    u8 pad90[0x1C];
    Arrows toggles[5];
    s32 unkD4, unkD8;
    u8 padDC[0x18];
    f32 outputs[3];
    f32 musicBars[10], effectBars[10];
    Arrows listener;
    u8 pad158[0x18];
    Arrows cameraAxis, wideScreen;
    s32 unk180, unk184;
    s32 group, item;
};

extern "C" {
void *func_002716BC();
s32 func_003713F8(void *, const Name &);
Name func_003714A0(void *, const Name &);
s32 strcmp(const char *, const char *);
extern const char D_006F4AA0[], D_006F4AA8[], D_006F4AB8[], D_006F4AC0[], D_006F4AC8[];
extern const Name D_006F4860, D_006F4880, D_006F48A0, D_006F48C0, D_006F48E0, D_006F4900, D_006F4920, D_006F4940;
extern const Name D_006F4960, D_006F4980, D_006F49A0, D_006F49C0, D_006F49E0, D_006F4A00, D_006F4A20, D_006F4A40;
extern const Name D_006F4A60, D_006F4A80;
}

static inline u8 get_flag(void *table, Name key) { return func_003713F8(table, key); }
static inline f32 get_level(void *table, Name key)
{
    s32 bits = func_003713F8(table, key);
    return *(f32 *)&bits;
}
static inline Name get_name(void *table, Name key) { return func_003714A0(table, key); }
static inline bool is_named(const char *text, const Name &name) { return strcmp(text, (const char *)&name) == 0; }

/* Highlight of the arrow or bar that shows the current setting. */
#define LIT 1.0f

/* Open the option menu: light the arrows and bars that match the stored settings. */
extern "C" void func_002A2FD8(OptionMenu *menu)
{
    s32 *row = menu->rows;
    for (s32 i = 7; i >= 0; --i)
        *row++ = 0;
    menu->group = 0;
    menu->toggles[0].left = get_flag(func_002716BC(), D_006F4860) == 1 ? LIT : 0.0f;
    menu->toggles[0].right = get_flag(func_002716BC(), D_006F4880) == 0 ? LIT : 0.0f;
    menu->toggles[1].left = get_flag(func_002716BC(), D_006F48A0) == 1 ? LIT : 0.0f;
    menu->toggles[1].right = get_flag(func_002716BC(), D_006F48C0) == 0 ? LIT : 0.0f;
    menu->toggles[2].left = get_flag(func_002716BC(), D_006F48E0) == 1 ? LIT : 0.0f;
    menu->toggles[2].right = get_flag(func_002716BC(), D_006F4900) == 0 ? LIT : 0.0f;
    menu->toggles[3].left = get_flag(func_002716BC(), D_006F4920) == 1 ? LIT : 0.0f;
    menu->toggles[3].right = get_flag(func_002716BC(), D_006F4940) == 0 ? LIT : 0.0f;
    menu->toggles[4].left = get_flag(func_002716BC(), D_006F4960) == 1 ? LIT : 0.0f;
    menu->toggles[4].right = get_flag(func_002716BC(), D_006F4980) == 0 ? LIT : 0.0f;
    Name method;
    method = get_name(func_002716BC(), D_006F49A0);
    menu->outputs[0] = is_named(D_006F4AA0, method) ? LIT : 0.0f;
    menu->outputs[1] = is_named(D_006F4AA8, method) ? LIT : 0.0f;
    menu->outputs[2] = is_named(D_006F4AB8, method) ? LIT : 0.0f;
    {
        s32 last = (s32)(get_level(func_002716BC(), D_006F49C0) * 10.0f);
        f32 *bars = menu->musicBars;
        for (s32 i = 0; i < 10; ++i) {
            if (i <= last)
                bars[i] = LIT;
            else
                bars[i] = 0.0f;
        }
    }
    {
        s32 last = (s32)(get_level(func_002716BC(), D_006F49E0) * 10.0f);
        f32 *bars = menu->effectBars;
        for (s32 i = 0; i < 10; ++i) {
            if (i <= last)
                bars[i] = LIT;
            else
                bars[i] = 0.0f;
        }
    }
    Name point;
    point = get_name(func_002716BC(), D_006F4A00);
    menu->listener.left = is_named(D_006F4AC0, point) ? LIT : 0.0f;
    menu->listener.right = is_named(D_006F4AC8, point) ? LIT : 0.0f;
    menu->cameraAxis.left = get_flag(func_002716BC(), D_006F4A20) == 1 ? LIT : 0.0f;
    menu->cameraAxis.right = get_flag(func_002716BC(), D_006F4A40) == 0 ? LIT : 0.0f;
    menu->wideScreen.left = get_flag(func_002716BC(), D_006F4A60) == 0 ? LIT : 0.0f;
    menu->wideScreen.right = get_flag(func_002716BC(), D_006F4A80) == 1 ? LIT : 0.0f;
    menu->unk8C = 0;
    menu->unk180 = 0;
    menu->unk184 = 0;
    menu->unkD4 = 0;
    menu->unkD8 = 0;
    menu->unk78 = LIT;
    menu->unk80 = LIT;
#ifdef VERSION_SCPS_15096
    /* matching device: keep the reset after both highlight stores. */
    asm volatile ("" ::: "memory");
    menu->unk88 = 0;
#else
    menu->unk88 = 0;
    menu->item = 1;
#endif
}
