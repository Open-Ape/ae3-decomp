// Show the caption whose value range contains the given value, replacing the caption on screen.
// Every table slot passed over before the match also releases the current caption.
#include "common.h"
#include "m2c_ee_packed.h"

struct Entry {
    s16 lo, hi; // both 0: unused slot
    char name[0x40];
};

struct Caption;

#if defined(VERSION_SCPS_15096)
#define CAPTION_X 256.0f
#elif defined(VERSION_SCES_53642)
#define CAPTION_X 112.0f
#else
#define CAPTION_X 136.0f
#endif

extern "C" {
s32 func_0037052C(s32 handle); // is the handle valid
Caption *func_003704E8(s32 handle);
void func_001F0268(Caption *);
// matching device: the definition types the second argument as a word; it is the address of the name
s32 func_001E8D68(const char *owner, const char *name);
void func_001E744C(Caption *, s32);
void func_001E7464(Caption *, s32);
void func_001E7484(Caption *, s32);
void func_001E7490(Caption *, s32);
// matching device: the definition returns the previous scale, which is not used here
void func_001E74AC(Caption *, f32 scale);
#ifdef VERSION_SCPS_15096
void func_001E7614(Caption *, m2c_ee_v4si position);
#else
// matching device: the definition takes the flag as a byte; the zero is passed as a word here
void func_001E7614(Caption *, m2c_ee_v4si position, s32);
#endif
void func_001E4A64(Caption *, u32 layer, f32 r, f32 g, f32 b, f32 a, f32 time);
void func_001E4BC4(Caption *, u32 layer, f32 r, f32 g, f32 b, f32 a, f32 time);
extern s32 D_006318A8; // handle of the caption on screen
}

// {x, y} below the already packed {z, w}
static inline m2c_ee_v4si WithXY(f32 x, f32 y, s128 zw)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return __builtin_mips5900_ppacw((m2c_ee_v4si)zw, (m2c_ee_v4si)xy);
}

static inline void Release()
{
    if ((u8)func_0037052C(D_006318A8)) {
        func_001F0268(func_003704E8(D_006318A8));
    }
}

static inline void Show(const char *name)
{
    f32 one = 1.0f;
    f32 zero = 0.0f;

    D_006318A8 = func_001E8D68("caption", name);
    func_001E744C(func_003704E8(D_006318A8), 1);
    func_001E7484(func_003704E8(D_006318A8), 1);

    // matching device: z and w are packed before the x and y constants are loaded
    s128 zw = m2c_ee_ppacw_bits(one, one);
    m2c_ee_v4si position = WithXY(CAPTION_X, 368.0f, zw);
#ifdef VERSION_SCPS_15096
    func_001E7614(func_003704E8(D_006318A8), position);
#else
    func_001E7614(func_003704E8(D_006318A8), position, 0);
#endif
    func_001E74AC(func_003704E8(D_006318A8), one);

    Caption *caption = func_003704E8(D_006318A8);
    func_001E4BC4(caption, 2, one, one, one, one, zero);
    func_001E4A64(caption, 2, one, one, one, one, zero);
#ifdef VERSION_SCPS_15096
    func_001E7464(func_003704E8(D_006318A8), 1);
#else
    func_001E7464(func_003704E8(D_006318A8), 0);
#endif
    func_001E7490(func_003704E8(D_006318A8), 0);
}

extern "C" void func_00116320(Entry **table, s32 value)
{
    for (s32 i = 0; i < 15; i++) {
        s32 hi = (*table)[i].hi;
        s32 lo = (*table)[i].lo;
        // matching device: the three tests are evaluated up front, as 32-bit flags in this order
        s32 noHi = hi == 0;
        s32 empty = lo == 0;
        s32 below = value < lo;
        empty &= noHi;

        if (!empty && !below && value <= hi) {
            Release();
            Show((*table)[i].name);
            return;
        }
        Release();
    }
}
