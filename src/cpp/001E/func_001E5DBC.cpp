#include "m2c_ee_packed.h"
#include "text_letter.h"

/* Iterator over a vector of handles, compared through references as in the C++ library. */
struct Iterator {
    s32 *p;
    Iterator() : p(0) {}
    Iterator(s32 *const &q) : p(q) {}
    s32 &operator*() const { return *p; }
    Iterator &operator++() { ++p; return *this; }
    s32 *const &base() const { return p; }
};
static inline bool operator!=(const Iterator &a, const Iterator &b) { return a.base() != b.base(); }
static inline Iterator begin(const HandleList &list) { return Iterator(list.first); }
static inline Iterator end(const HandleList &list) { return Iterator(list.last); }

extern "C" {
s32 func_0037052C(s32);
TextLetter *func_003704E8(s32);
void func_001E3518(TextLetter *, u32, s128);
}

/* The low pair is packed first here, unlike in m2c_ee_vec4_bits. */
static inline s128 packXYZW(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Centres a text: moves the letters of the line and of the page to the left by half the width of the line. */
extern "C" void func_001E5DBC(TextLabel *self)
{
    if (self->panel->style.centred) {
        Iterator i;
        f32 distance = self->panel->style.dx * 0.5f;
        for (i = begin(self->panel->line); i != end(self->panel->line); ++i) {
            if ((u8)func_0037052C(*i)) {
                func_003704E8(*i)->centred = true;
                s128 offset = packXYZW(-distance, 0.0f, 0.0f, 0.0f);
                func_001E3518(func_003704E8(*i), 0, offset);
            }
        }
        if (self->panel->style.centred) {
            Iterator j;
            for (j = begin(self->panel->page); j != end(self->panel->page); ++j) {
                if ((u8)func_0037052C(*j)) {
                    func_003704E8(*j)->centred = true;
                    s128 offset = packXYZW(-distance, 0.0f, 0.0f, 0.0f);
                    func_001E3518(func_003704E8(*j), 0, offset);
                }
            }
        }
    }
}
