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

struct Label {
    char text[0x20];
    Label &operator=(const char *s)
    {
        snprintf(text, 0x20, s);
        return *this;
    }
};
struct B_002B55CC {
    v4si pos;
    v4si scale;
    Label name;
    s32 f40;
    f32 f44;
    bool f48, f49, f4A, f4B, f4C, f4D;
    B_002B55CC();
};

B_002B55CC::B_002B55CC()
{
    f40 = 0;
    f44 = 1.0f;
    f48 = true;
    f49 = true;
    f4A = false;
    f4B = true;
    f4C = true;
    pos = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    scale = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
    f4D = false;
    name = "conte";
}
