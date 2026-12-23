// Shows one of two named items, or neither, depending on the mode the key list gives for this time.
// Items missing from the list are first created with an identity matrix.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* matching device: the first row is a plain quadword and the others are vectors, which fixes the copy order. */
struct Matrix {
    s128 x;
    v4si y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct Name { s128 lo, hi; };
struct Item { u8 pad[0x30]; bool visible; };

extern "C" {
extern const char D_006EC510[], D_006EC520[], D_006EC530[];
Name Octaword_fromText(const char *);
/* matching device: declared with the arguments passed here; the definition elsewhere uses plain words. */
s32 func_00266A80(const Name &, s32 *, f32);
/* matching device: untyped pointers; the definitions elsewhere use other pointer or word types. */
void *func_00281870();
void *func_00281994(void *);
Item *func_00280190(void *, const Name &);
void func_00441F40(Matrix *);
Item *func_0027F8CC(void *, const Name &, const Matrix &, s32);
}

struct IdentityMatrix : Matrix {
    IdentityMatrix()
    {
        Matrix m;
        func_00441F40(&m);
        v2di zero = (v2di)(s128)0;
        v2di w = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
        v2di y = __builtin_mips5900_pcpyud(w, zero);
        m.w = (v4si)w;
        m.y = (v4si)y;
        v4si x = __builtin_mips5900_prot3w((v4si)y);
        m.x = (s128)x;
        v4si z = __builtin_mips5900_prot3w(x);
        m.z = z;
        this->w = m.w;
        this->z = m.z;
        this->y = m.y;
        this->x = m.x;
    }
};

extern "C" void func_002626FC(f32 time)
{
    s32 mode = 0;
    Name first = Octaword_fromText(D_006EC510);
    Name second = Octaword_fromText(D_006EC520);
    if (func_00266A80(Octaword_fromText(D_006EC530), &mode, time)) {
        void *list = func_00281994(func_00281870());
        if (!func_00280190(list, first))
            func_0027F8CC(list, first, IdentityMatrix(), 0);
        if (!func_00280190(list, second))
            func_0027F8CC(list, second, IdentityMatrix(), 0);
        Item *item;
        switch (mode) {
        case 0:
            if ((item = func_00280190(list, first)))
                item->visible = false;
            if ((item = func_00280190(list, second)))
                item->visible = false;
            break;
        case 1:
            if ((item = func_00280190(list, first)))
                item->visible = true;
            if ((item = func_00280190(list, second)))
                item->visible = false;
            break;
        case 2:
            if ((item = func_00280190(list, first)))
                item->visible = false;
            if ((item = func_00280190(list, second)))
                item->visible = true;
            break;
        }
    }
}
