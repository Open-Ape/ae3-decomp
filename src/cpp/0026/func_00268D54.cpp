// func_00268D54: draws every node of the owner's skeleton (count at 0xC4): its matrix (owner matrix at 0x50 times the
// node's local matrix) and its name at the node position.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

struct Vec4 {
    v4si v;
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix() throw();
};

struct Skel {
    u8 pad[0xC4];
    s32 count;
};

struct Owner {
    u8 pad[0x50];
    Matrix m;
    u8 pad2[0xFC - 0x90];
    Skel *skel;
};

extern "C" {
Matrix *func_00441F70(Matrix *dst, const Matrix *a, const Matrix *b) throw();
const Matrix *func_0023CE90(Skel *) throw();
const char *func_0023C180(Skel *, s32) throw();
void func_00247F38(DbgDraw *, const Matrix *) throw();
void func_00247918(DbgDraw *, v4si, const char *, s32) throw();
}

extern "C" void func_00268D54(Owner *o)
{
    Skel *s = o->skel;
    const Matrix *local = func_0023CE90(s);
    for (s32 i = 0; i < s->count; i++) {
        Matrix m;
        func_00441F70(&m, &o->m, &local[i]);
        func_00247F38(&GetD_0072C6E0(), &m);
        const char *name = func_0023C180(s, i);
        v4si pos = m.r[3].v;
        func_00247918(&GetD_0072C6E0(), pos, name, -2);
    }
}
