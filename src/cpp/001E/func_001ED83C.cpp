#include "common.h"

struct FontMetrics {
    int bounds[4], advance, bearing;
};
struct Entry {
    s32 w[6];
};
struct Glyph {
    s32 code;
    FontMetrics m;
};
struct Font {
    u32 magic;
    u32 count;
    u8 pad8[8];
    Glyph glyphs[1];
};

extern FontMetrics D_0073A1B8;
extern "C" Entry *func_001ED9B8(int id);
extern "C" void func_001ED75C(int index);

extern "C" FontMetrics *func_001ED83C(u16 index, Font *font)
{
    FontMetrics *m = (FontMetrics *)func_001ED9B8((u16)(index + 0x1D));
    u32 magic = 0x12345678;
    if (m == 0) {
        if (font->magic == magic && index < font->count) {
            Glyph *g = font->glyphs;
            g += index;
            m = &D_0073A1B8;
            *m = g->m;
            func_001ED75C(index);
        } else {
            m = 0;
        }
    }
    return m;
}
