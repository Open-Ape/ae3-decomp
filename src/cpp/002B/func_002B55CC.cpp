#include "common.h"
typedef int v4si __attribute__((vector_size(16)));
extern "C" int snprintf(char *, unsigned int, const char *, ...);

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct StyleName {
    char text[0x20];
    StyleName &operator=(const char *s)
    {
        snprintf(text, 0x20, s);
        return *this;
    }
};
/* The class TextMessage (include/text_message.h) with the name of the style as a class of its own. */
struct B_002B55CC {
    v4si place;
    v4si size;
    StyleName styleName;
    s32 handle;
    f32 opacity;
    bool stays, instant, fadesIn, visible, showsNextPage, centred;
    B_002B55CC();
};

B_002B55CC::B_002B55CC()
{
    handle = 0;
    opacity = 1.0f;
    stays = true;
    instant = true;
    fadesIn = false;
    visible = true;
    showsNextPage = true;
    place = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    size = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
    centred = false;
    styleName = "conte";
}
