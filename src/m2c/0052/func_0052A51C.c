#include "common.h"

typedef struct { s128 a, b; } Key;
#define AT(t, o) (*(t *)(self + (o)))

s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(s32);
/* The later versions have a third argument: 0 for a place in pixels, which is then fitted to a European screen. */
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, u128);
#define PLACE_LABEL(label, position) func_001E7614(label, position)
#else
void func_001E7614(s32, u128, u8);
#define PLACE_LABEL(label, position) func_001E7614(label, position, 0)
#endif
void func_001E7708(s32, u128);
void func_001E7464(s32, int);
void func_001E744C(s32, int);
void func_0035AB88(Key *, const char *);
s32 func_001E8BE8(const char *, const char *, const Key *);
/* Is this a demo disc? The Japanese version compares the language number, the later versions keep the answer in a flag. */
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
static inline _Bool isDemo(void) { return D_006354CC == 1; }
#else
extern u8 D_00647930;
static inline _Bool isDemo(void) { return D_00647930; }
#endif
extern const char *D_006F1078[];
extern char D_006F0D90[];
extern char D_006F0DC8[];
extern char D_006F12B8[];

void func_0052A51C(u8 *self) {
    Key a, b;
    if (func_0037052C(AT(s32, 0x118)) & 0xFF)
        func_001F0268(func_003704E8(AT(s32, 0x118)));
    if (isDemo()) {
        func_0035AB88(&b, D_006F0DC8);
        *(s32 *)(self + 0x118) = func_001E8BE8(D_006F0D90, D_006F1078[AT(int, 0xB0) + AT(int, 0x140)], &b);
    } else {
        func_0035AB88(&a, D_006F12B8);
        *(s32 *)(self + 0x118) = func_001E8BE8(D_006F0D90, D_006F1078[AT(int, 0xB0) + AT(int, 0x140)], &a);
    }
    func_001E7464(func_003704E8(AT(s32, 0x118)), 1);
    func_001E744C(func_003704E8(AT(s32, 0x118)), 1);
    PLACE_LABEL(func_003704E8(AT(s32, 0x118)), AT(u128, 0x120));
    func_001E7708(func_003704E8(AT(s32, 0x118)), AT(u128, 0x130));
}
