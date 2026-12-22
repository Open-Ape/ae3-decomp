#include "quadword_pair.h"

/* matching device: use VU0 for positions and -fforce-addr for the indexed key lookup. */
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

struct ShopLabel {
    QuadwordPair name;
    s32 id;
    u32 value;
};

struct HobbyShop {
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
    u8 pad1D4[12];
    s32 id;
    u8 pad1E4[12];
    QuadwordPair name;
    s32 label, separator, number;
};

extern "C" {
extern s32 D_006499D4;
extern u8 D_006354D0;
extern ShopItem D_006E5868[];
extern char D_006E5150[], D_006E5160[], D_006E5350[], D_006E5300[], D_006E5568[];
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
/* Forwards the key and label to func_00229058. */
s32 func_00229238(void *, const char *, ShopLabel *);
void func_002271BC(HobbyShop *);
void func_002228EC(char *, u32);
/* matching device: pass the 32-byte result slot directly to avoid a second copy. */
void func_0035AB88(QuadwordPair *, const char *);
extern char D_006E52B8[];
s32 func_00362178(const QuadwordPair &);
void *func_002A8FFC(void *, const char *);
/* Forwards all three scale factors to func_0038DE20. */
void func_002A8988(void *, f32, f32, f32);
s32 sprintf(char *, const char *, ...);
}

static inline Vec add(Vec v, Vec step)
{
    return __builtin_mips5900_vadd(15, v, step, v);
}

static inline Packed shifted(HobbyShop *menu)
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

extern "C" void func_00227DB8(HobbyShop *menu, s32 index)
{
    QuadwordPair style, scratch;
    ShopLabel label;
    char text[64];
    s32 balance = D_006499D4;
    s32 cost = D_006E5868[menu->selection].price;

    if ((u8)func_0037052C(menu->label))
        func_001F0268((void *)func_003704E8(menu->label));
    if ((u8)func_0037052C(menu->separator))
        func_001F0268((void *)func_003704E8(menu->separator));
    if (balance < cost) {
        scratch = menu->style;
        menu->label = func_001E8BE8(D_006E5160, D_006E5350, scratch);
        PLACE_LABEL((void *)func_003704E8(menu->label), menu->position);
        menu->state = 7;
        return;
    }

#ifndef VERSION_SCPS_15096
    u8 reverse = D_006354D0;
#endif
    func_00222824(menu->wallet, -cost);
    label.id = -1;
    label.value = 0;
    label.name.words[0] = 0;
    label.name.words[1] = 0;
    func_00229238(menu->items, D_006E5868[index].key, &label);
    style = menu->style;
    menu->label = func_001E8BE8(D_006E5150, (const char *)&label.name, style);
    func_001E744C((void *)func_003704E8(menu->label), 1);
#ifdef VERSION_SCPS_15096
    PLACE_LABEL((void *)func_003704E8(menu->label), shifted(menu));
#else
    if (reverse) {
        /* matching device: keep the two-step result in a local vector across the call. */
        register Vec v asm("vf2") = add((Vec)menu->position, menu->step);
        /* matching device: accumulate both steps in vf2. */
        asm("" : "+j"(v));
        v = add(v, menu->step);
        /* matching device: spill vf2 before resolving the handle. */
        asm("" : "+j"(v));
        volatile Vec saved = v;
        void *object = (void *)func_003704E8(menu->label);
        /* matching device: reload into vf2 and transfer the packed result directly to a1. */
        register Vec result asm("vf2") = saved;
        register Packed packed asm("a1");
        asm("qmfc2.ni %0,%1" : "=r"(packed) : "j"(result));
        PLACE_LABEL(object, packed);
    } else {
        PLACE_LABEL((void *)func_003704E8(menu->label), shifted(menu));
    }
#endif

    style = menu->style;
    menu->separator = func_001E8BE8(D_006E5160, D_006E5300, style);
#ifdef VERSION_SCPS_15096
    PLACE_LABEL((void *)func_003704E8(menu->separator), shifted(menu));
#else
    if (reverse)
        PLACE_LABEL((void *)func_003704E8(menu->separator), menu->position);
    else
        PLACE_LABEL((void *)func_003704E8(menu->separator), shifted(menu));
#endif

    if (menu->selection == 4)
        func_002228EC(text, label.value);
    else
        sprintf(text, D_006E5568, menu->selection);
    style = menu->style;
    menu->number = func_001E8BE8(D_006E5160, text, style);
    func_001E744C((void *)func_003704E8(menu->number), 1);
#ifdef VERSION_SCPS_15096
    PLACE_LABEL((void *)func_003704E8(menu->number), menu->position);
#else
    if (reverse)
        PLACE_LABEL((void *)func_003704E8(menu->number), shifted(menu));
    else
        PLACE_LABEL((void *)func_003704E8(menu->number), menu->position);
#endif

    func_002271BC(menu);
    menu->state = 5;
    menu->id = label.id;
    menu->name = label.name;
    if ((u32)menu->selection - 1 < 3)
        func_0035AB88(&scratch, D_006E52B8);
    else
        scratch = menu->sound;
    func_00362178(scratch);
    func_002A8988(func_002A8FFC(menu->page, D_006E5868[menu->selection].name), 0.4f, 0.4f, 0.4f);
}
