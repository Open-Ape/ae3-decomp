/* Debug-draw: build a vector primitive in the primitive list (flagged when the vector is not unit length) and commit it. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Opt {
    bool a;
    bool b;
};

struct Flags {
    bool b0;
    bool b1;
    bool b2;

};

struct Prim {
    virtual u8 *draw(u8 *pkt);
    virtual void v1();
    virtual s32 alive();
    virtual s32 size();
    Flags flags;
    Prim() { flags.b2 = false; flags.b0 = true; flags.b1 = true; }
};

struct Owner {
    const Opt *opt;
};

extern "C" {
s128 simd_withW(s128 v, f32 s);
void DbgDrawState_add(const Opt *o, Prim *p);
f32 Vector_getW(v4si v);
}

struct DebugPrimitive_Marker : Prim {
    v4si v;
    f32 f;
    v4si w;
    DebugPrimitive_Marker(v4si a, f32 b, v4si c) : v((v4si)simd_withW((s128)a, 1.0f))
    {
        f = b;
        w = c;
        if (Vector_getW(c) != 1.0f) {
            bool on = true;
            /* matching device: preserve the flag store after the comparison. */
            while (0) {}
            flags.b2 = on;
        }
    }
    u8 *draw(u8 *pkt);
    void v1();
    s32 alive();
    s32 size();
};

extern "C" {
extern Prim *D_00649394;
void DbgDraw_addMarker(const Owner *o, v4si a, v4si c, f32 b);
}

void DbgDraw_addMarker(const Owner *o, v4si a, v4si c, f32 b)
{
    Prim *p = new (D_00649394) DebugPrimitive_Marker(a, b, c);
    DbgDrawState_add(o->opt, p);
}
