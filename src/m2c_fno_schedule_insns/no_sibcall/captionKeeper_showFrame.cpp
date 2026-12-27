// Show the caption whose value range contains the given value, replacing the caption on screen.
// Every table slot passed over before the match also releases the current caption.
#include "common.h"
#include "m2c_ee_packed.h"
#include "screen_layout.h"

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
s32 SHandle_isAlive(s32 handle); // is the handle valid
Caption *SHandle_h2p(s32 handle);
void CTask_kill(Caption *);
// matching device: the definition types the second argument as a word; it is the address of the name
s32 text_createUtf8(const char *owner, const char *name);
void TextLabel_setStays(Caption *, s32);
void TextLabel_setCentred(Caption *, s32);
void TextLabel_setInstant(Caption *, s32);
void TextLabel_setFadesIn(Caption *, s32);
// matching device: the definition returns the previous scale, which is not used here
f32 TextLabel_setOpacity(Caption *, f32 scale);
void TextLabel_fadeShade(Caption *, f32 r, f32 g, f32 b, f32 a, f32 time, u32 layer);
void TextLabel_fadeTint(Caption *, f32 r, f32 g, f32 b, f32 a, f32 time, u32 layer);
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
    if ((u8)SHandle_isAlive(D_006318A8)) {
        CTask_kill(SHandle_h2p(D_006318A8));
    }
}

static inline void Show(const char *name)
{
    f32 one = 1.0f;
    f32 zero = 0.0f;

    D_006318A8 = text_createUtf8("caption", name);
    TextLabel_setStays(SHandle_h2p(D_006318A8), 1);
    TextLabel_setInstant(SHandle_h2p(D_006318A8), 1);

    // matching device: z and w are packed before the x and y constants are loaded
    s128 zw = m2c_ee_ppacw_bits(one, one);
    m2c_ee_v4si position = WithXY(CAPTION_X, 368.0f, zw);
    PLACE_LABEL(SHandle_h2p(D_006318A8), position);
    TextLabel_setOpacity(SHandle_h2p(D_006318A8), one);

    Caption *caption = SHandle_h2p(D_006318A8);
    TextLabel_fadeTint(caption, one, one, one, one, zero, 2);
    TextLabel_fadeShade(caption, one, one, one, one, zero, 2);
#ifdef VERSION_SCPS_15096
    TextLabel_setCentred(SHandle_h2p(D_006318A8), 1);
#else
    TextLabel_setCentred(SHandle_h2p(D_006318A8), 0);
#endif
    TextLabel_setFadesIn(SHandle_h2p(D_006318A8), 0);
}

extern "C" void captionKeeper_showFrame(Entry **table, s32 value)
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
