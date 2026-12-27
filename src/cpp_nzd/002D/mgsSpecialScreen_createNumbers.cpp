#include "common.h"
#include "screen_layout.h"

struct Formats {
    const char *f[2];
};

extern "C" {
s32 SHandle_h2p(s32);
s32 text_createUtf8(const char *, const char *);
int sprintf(char *, const char *, ...);
extern const Formats D_006FD010, D_006FD028;
extern const char D_006FD030[];
extern const char D_006FD040[];
extern s32 language_current;

#ifdef VERSION_SCPS_15096
/* Writes the three results on the screen: play time, number of dog tags and number of rescued hostages. */
void mgsSpecialScreen_createNumbers(u8 *self)
{
    char buf[64];
    s32 t = *(s32 *)(self + 0xF0);
    s32 m = t / 60;
    sprintf(buf, "%02d:%02d:%02d", m / 60, m % 60, t % 60);
    *(s32 *)(self + 0x108) = text_createUtf8("dummy", buf);
    PLACE_LABEL(SHandle_h2p(*(s32 *)(self + 0x108)), m2c_ee_vec4_bits(300, 104, 1, 1));
    sprintf(buf, "%2dまい", *(s32 *)(self + 0xEC));
    *(s32 *)(self + 0x110) = text_createUtf8("dummy", buf);
    PLACE_LABEL(SHandle_h2p(*(s32 *)(self + 0x110)), m2c_ee_vec4_bits(356, 144, 1, 1));
    sprintf(buf, "%2dひき", *(s32 *)(self + 0xE8));
    *(s32 *)(self + 0x10C) = text_createUtf8("dummy", buf);
    PLACE_LABEL(SHandle_h2p(*(s32 *)(self + 0x10C)), m2c_ee_vec4_bits(356, 184, 1, 1));
}
#else
/* Writes the three results on the screen: play time, number of dog tags and number of rescued hostages. */
void mgsSpecialScreen_createNumbers(u8 *self)
{
    char buf[64];
    Formats a = D_006FD010;
    Formats b = D_006FD028;
    s32 t = *(s32 *)(self + 0xF0);
    s32 jp = language_current == 14;
    s32 m = t / 60;
    sprintf(buf, D_006FD030, m / 60, m % 60, t % 60);
    *(s32 *)(self + 0x108) = text_createUtf8(D_006FD040, buf);
    PLACE_LABEL(SHandle_h2p(*(s32 *)(self + 0x108)), m2c_ee_vec4_bits(300, 104, 1, 1));
    sprintf(buf, a.f[jp], *(s32 *)(self + 0xEC));
    *(s32 *)(self + 0x110) = text_createUtf8(D_006FD040, buf);
    PLACE_LABEL(SHandle_h2p(*(s32 *)(self + 0x110)), m2c_ee_vec4_bits(356, 144, 1, 1));
    sprintf(buf, b.f[jp], *(s32 *)(self + 0xE8));
    *(s32 *)(self + 0x10C) = text_createUtf8(D_006FD040, buf);
    PLACE_LABEL(SHandle_h2p(*(s32 *)(self + 0x10C)), m2c_ee_vec4_bits(356, 184, 1, 1));
}
#endif
}
