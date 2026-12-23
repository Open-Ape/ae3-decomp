#include "common.h"
#include "demo_disc.h"
#include "screen_layout.h"

typedef struct { s128 a, b; } Key;
#define AT(t, o) (*(t *)(self + (o)))

s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(s32);
void func_001E7708(s32, u128);
void func_001E7464(s32, int);
void func_001E744C(s32, int);
void Octaword_fromText(Key *, const char *);
s32 func_001E8BE8(const char *, const char *, const Key *);
extern const char *D_006F1078[];
extern char D_006F0D90[];
extern char D_006F0DC8[];
extern char D_006F12B8[];

void func_0052A51C(u8 *self) {
    Key a, b;
    if (func_0037052C(AT(s32, 0x118)) & 0xFF)
        func_001F0268(func_003704E8(AT(s32, 0x118)));
    if (isDemo()) {
        Octaword_fromText(&b, D_006F0DC8);
        *(s32 *)(self + 0x118) = func_001E8BE8(D_006F0D90, D_006F1078[AT(int, 0xB0) + AT(int, 0x140)], &b);
    } else {
        Octaword_fromText(&a, D_006F12B8);
        *(s32 *)(self + 0x118) = func_001E8BE8(D_006F0D90, D_006F1078[AT(int, 0xB0) + AT(int, 0x140)], &a);
    }
    func_001E7464(func_003704E8(AT(s32, 0x118)), 1);
    func_001E744C(func_003704E8(AT(s32, 0x118)), 1);
    PLACE_LABEL(func_003704E8(AT(s32, 0x118)), AT(u128, 0x120));
    func_001E7708(func_003704E8(AT(s32, 0x118)), AT(u128, 0x130));
}
