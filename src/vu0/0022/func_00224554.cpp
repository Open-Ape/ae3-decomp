#include "quadword_pair.h"

/* matching device: enable VU0 registers for the position adjustment. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Packed __attribute__((vector_size(16)));

/* Inferred from the price comparison, label copies and position updates. */
struct ShopItem {
    const char *name;
    f32 value;
    s32 unk8;
    const char *key;
    s32 price;
};

struct ShopMenu {
    s32 unk0, state, unk8;
    u8 page[8], items[16];
    s32 wallet[7];
    Packed position;
    Vec step;
    u8 pad60[0x60];
    QuadwordPair sound;
    u8 padE0[0x40];
    QuadwordPair style;
    u8 pad140[0x90];
    s32 selection;
    s32 unk1D4, pending;
    s32 label, separator;
    u8 pad1E4[0xC];
    u8 special[0x20];
};

extern "C" {
extern s32 D_006499D4;
extern u8 D_006354D0;
extern ShopItem D_006E56B8[];
extern char D_006E5360[], D_006E5160[], D_006E5350[], D_006E5300[], D_006E5238[];
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(void *);
s32 func_001E8BE8(const char *, const char *, QuadwordPair);
void func_001E744C(void *, s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, Packed);
#define PLACE_LABEL(label, position) func_001E7614(label, position)
#else
void func_001E7614(void *, Packed, u8);
#define PLACE_LABEL(label, position) func_001E7614(label, position, 0)
#endif
void func_00222824(s32 *, s32);
void func_00222548(void *, f32);
void func_00222734(void *, f32);
void func_002227B8(void *);
void func_002225EC(void *, s32);
void func_002226D0(void *, s32);
void func_0022266C(void *, s32);
void func_002220E4(void *, void *);
void func_002236D8(ShopMenu *);
void *func_002A8FFC(void *, const char *);
/* Forwards all three scale factors to func_0038DE20. */
void func_002A8988(void *, f32, f32, f32);
s32 sprintf(char *, const char *, ...);
}

static inline Vec add(Vec v, Vec step)
{
    return __builtin_mips5900_vadd(15, v, step, v);
}

static inline Packed shifted(ShopMenu *menu)
{
    Packed p = menu->position;
    /* matching device: pass the packed position through a general register. */
    asm("" : "+r"(p));
    Vec step = menu->step;
    Vec v = add((Vec)p, step);
    /* matching device: keep the step live so the sum reuses the position register. */
    asm("" : "+j"(v) : "j"(step));
    return (Packed)v;
}

extern "C" void func_00224554(ShopMenu *menu)
{
    QuadwordPair style, errorStyle;
    char text[64];
    s32 balance = D_006499D4;
    s32 cost = D_006E56B8[menu->selection].price;

    if ((u8)func_0037052C(menu->label))
        func_001F0268((void *)func_003704E8(menu->label));
    if ((u8)func_0037052C(menu->separator))
        func_001F0268((void *)func_003704E8(menu->separator));
    if (balance < cost) {
        errorStyle = menu->style;
        menu->label = func_001E8BE8(D_006E5160, D_006E5350, errorStyle);
        PLACE_LABEL((void *)func_003704E8(menu->label), menu->position);
        menu->state = 7;
        return;
    }

    func_00222824(menu->wallet, -cost);
    switch (menu->selection) {
    case 0: func_00222548(menu->wallet, 20.0f); break;
    case 1: func_00222548(menu->wallet, 100.0f); break;
    case 2: func_00222734(menu->wallet, 100.0f); break;
    case 3: func_002227B8(menu->wallet); break;
    case 4: func_002225EC(menu->wallet, 1); break;
    case 5: func_002226D0(menu->wallet, 1); break;
    case 6: func_0022266C(menu->wallet, 1); break;
    case 7:
        func_002220E4(menu->special, menu->items);
        menu->state = 4;
        menu->pending = 0;
        style = menu->style;
        menu->label = func_001E8BE8(D_006E5160, D_006E5360, style);
        PLACE_LABEL((void *)func_003704E8(menu->label), menu->position);
        func_002A8988(func_002A8FFC(menu->page, D_006E56B8[menu->selection].name), 0.4f, 0.4f, 0.4f);
        func_002236D8(menu);
        return;
    }
    func_002236D8(menu);
    menu->state = 5;
#ifndef VERSION_SCPS_15096
    u8 reverse = D_006354D0;
#endif
    sprintf(text, D_006E5238, menu->selection);
    style = menu->style;
    menu->label = func_001E8BE8(D_006E5160, text, style);
    func_001E744C((void *)func_003704E8(menu->label), 1);
#ifdef VERSION_SCPS_15096
    PLACE_LABEL((void *)func_003704E8(menu->label), menu->position);
#else
    if (reverse)
        PLACE_LABEL((void *)func_003704E8(menu->label), shifted(menu));
    else
        PLACE_LABEL((void *)func_003704E8(menu->label), menu->position);
#endif

    style = menu->style;
    menu->separator = func_001E8BE8(D_006E5160, D_006E5300, style);
    PLACE_LABEL((void *)func_003704E8(menu->separator), menu->position);
    func_002A8988(func_002A8FFC(menu->page, D_006E56B8[menu->selection].name), 0.4f, 0.4f, 0.4f);
}
