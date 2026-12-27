/* matching device: -Os -G0 -fno-cse-skip-blocks keeps the matrix and handle slots in call order. */
#include "common.h"
#include "name_compare.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The guard at D_0072C6C8 suggests a function-local drawing context. */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

/* matching device: the empty destructor keeps the last call from becoming a tail jump. */
struct Scope {
    ~Scope() {}
};

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy;
    v2di zw;
    /* matching device: pack lane values in the EE register. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack lane values in the EE register. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Name {
    v4si v[2];
    bool IsZero() const { return emptyName((u128)v[0]) && emptyName((u128)v[1]); }
};

struct Vec4 {
    v4si v;
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix() throw();
};

struct Handle {
    s32 w[4];
};

/* The virtual method and position are inferred from offsets 0xC and 0x30. */
struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 GetMatrix(v4si id, Matrix *m) throw();
    u8 pad[0x30 - 4];
    v4si pos;
};

extern const Name D_007192B0;
extern "C" {
void Octaword_fromText(Name *, const char *) throw();
s32 MessagePipe_takeTwoNames(void *node, const Name &key, char *text, Name *id) throw();
Handle *effects_playAt(Handle *, const Name &, v4si) throw();
Handle *effects_playWithMatrix(Handle *, const Name &, const Matrix *) throw();
s32 isDebugDisplayOn(void) throw();
void DbgDraw_addArrow(DbgDraw *, const Matrix *, v4si) throw();
}

/* Starts the effect that a script asked for by the message 'effect', at the named part of the object or at its position. */
extern "C" void playEffectFromMessage(Target *t, void *node)
{
    char text[0x20];
    Name id;
    Name key = D_007192B0;
    if (!MessagePipe_takeTwoNames(node, key, text, &id))
        return;

    Scope scope;
    /* matching device: reuse the buffer for the name and hold its address in s0. */
    register Name *slot asm("s0") = &key;
    Handle result;
    if (!id.IsZero()) {
        Matrix m;
        u8 ok = t->GetMatrix(id.v[0], &m);
        if (ok) {
            Octaword_fromText(slot, text);
            /* matching device: prepare the result address before the name argument. */
            Handle *dest = &result;
            asm("" : "+r"(dest));
            effects_playWithMatrix(dest, *slot, &m);
            if (isDebugDisplayOn())
                DbgDraw_addArrow(&GetD_0072C6E0(), &m, MakeVec4(1.0f, 0.0f, 0.0f, 1.0f));
            return;
        }
    }
    Octaword_fromText(slot, text);
    effects_playAt(&result, *slot, t->pos);
}
