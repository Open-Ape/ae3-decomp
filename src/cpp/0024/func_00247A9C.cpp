/* Debug-draw: build a primitive from two vectors and commit it. */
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
s128 func_0044C3C8(s128 v, f32 s);
void func_00248674(const Opt *o, Prim *p);
f32 func_0049E974(v4si v);
}

struct C_006AF148 : Prim {
    v4si v;
    v4si second;
    v4si w, last;
    C_006AF148(v4si a, v4si b, v4si c, v4si d) : v((v4si)func_0044C3C8((s128)a, 1.0f))
    {
        second = (v4si)func_0044C3C8((s128)b, 1.0f);
        w = c;
        last = d;
        if (func_0049E974(c) != 1.0f || func_0049E974(d) != 1.0f) {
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
void func_00247A9C(const Owner *o, v4si a, v4si c, v4si b, v4si d);
}

void func_00247A9C(const Owner *o, v4si a, v4si c, v4si b, v4si d)
{
    Prim *p = new (D_00649394) C_006AF148(a, b, c, d);
    func_00248674(o->opt, p);
}
