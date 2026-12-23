/* matching device: -mvu0-use-vf1-vf31 allows vector temporaries in the VU registers. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
register Vec unit asm("vf0");

struct Matrix {
    v4si x;
    v4si y;
    v4si z;
    v4si w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct Name { s128 part[2]; };
/* Inferred from the three initial stores and the pointer insertion. */
struct List {
    void **begin, **end, **limit;
    List() : begin(0), end(0), limit(0) {}
};

extern "C" {
extern const char D_006C1480[];
extern const char *D_00631218[];
void *func_00281870();
Name Octaword_fromText(const char *);
s32 func_0028197C(void *, const Name &);
void func_00441F40(Matrix *);
void *func_0027F8CC(s32, const Name &, const Matrix &, s32);
void func_0048546C(List *, void **);

}
/* The identity temporary is built in place from a local matrix; the statement order below was found by
   search (it decides the order of the eight row stores). */
struct IdentityMatrix : Matrix {
    IdentityMatrix()
    {
        Matrix m;
        func_00441F40(&m);
        v2di zero = (v2di)(s128)0;
        v2di w = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
        v2di y = __builtin_mips5900_pcpyud(w, zero);
        v4si x, z;
        m.y = (v4si)y;
        x = __builtin_mips5900_prot3w((v4si)y);
        this->x = x;
        m.x = (v4si)x;
        this->y = m.y;
        z = __builtin_mips5900_prot3w(x);
        m.z = (v4si)z;
        m.w = (v4si)w;
        this->z = m.z;
        this->w = m.w;
    }
};
extern "C" {
void func_00482174(List *list)
{
    /* matching device: keep the allocator slot before the two names. */
    u8 allocator[16] __attribute__((aligned(16)));
    list->begin = 0;
    list->end = 0;
    list->limit = 0;
    for (s32 i = 0; i < 9; ++i) {
        void *manager = func_00281870();
        const Name &key = Octaword_fromText(D_006C1480);
        s32 h = func_0028197C(manager, key);
        const Name &name = Octaword_fromText(D_00631218[i]);
        void *item = func_0027F8CC(h, name, IdentityMatrix(), 0);
        func_0048546C(list, &item);
    }
}
}
