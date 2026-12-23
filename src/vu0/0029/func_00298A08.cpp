#include "common.h"
#include "screen_layout.h"

typedef struct { s128 a, b; } Key;
#define AT(t, o) (*(t *)(self + (o)))

/* The Japanese version puts the middle of the text on the right side; the later ones let it begin on the left. */
#ifdef VERSION_SCPS_15096
#define TEXT_X 400
#define CENTRED 1
#else
#define TEXT_X 32
#define CENTRED 0
#endif

extern "C" {
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(s32);
void func_001E7464(s32, int);
void func_001E744C(s32, int);
s32 func_001E8BE8(const char *, const char *, const Key *);
int sprintf(char *, const char *, ...);
extern char D_006F0AF0[];
extern char D_006F0E28[];

void func_00298A08(u8 *self) {
    char name[96];
    Key k1;
    if (func_0037052C(AT(s32, 0x130)) & 0xFF)
        func_001F0268(func_003704E8(AT(s32, 0x130)));
    sprintf(name, D_006F0E28, AT(int, 8));
    k1 = AT(Key, 0x110);
    AT(s32, 0x130) = func_001E8BE8(D_006F0AF0, name, &k1);
    PLACE_LABEL(func_003704E8(AT(s32, 0x130)), m2c_ee_vec4_bits(TEXT_X, 32, 1, 1));
    func_001E7464(func_003704E8(AT(s32, 0x130)), CENTRED);
    func_001E744C(func_003704E8(AT(s32, 0x130)), 1);
}
}
