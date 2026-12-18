#include "common.h"

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Matrix {
    u128 r[4];
};

extern "C" f32 func_0049E974(u128);

struct C_006AF058 {
    virtual u8 *draw(u8 *pkt);
    bool b4, b5, b6;
    Matrix m;
    u128 v;
    C_006AF058(const Matrix &m_, u128 v_)
    {
        b4 = true;
        b5 = true;
        b6 = false;
        m.r[0] = m_.r[0];
        /* matching device: pin row 1 in t6 while the vtable address is formed. */
        register u128 row asm("t6") = m_.r[1];
        asm("" : "+r"(row));
        m.r[1] = row;
        m.r[2] = m_.r[2];
        m.r[3] = m_.r[3];
        v = v_;
        if (func_0049E974(v_) != 1.0f) {
            /* matching device: recreate the boolean after the length call. */
            bool on = true;
            b6 = on;
        }
    }
};

struct Ctx;
struct Owner {
    Ctx *ctx;
};

extern "C" {
extern void *D_00649394;
void func_00248674(Ctx *, C_006AF058 *);

void func_00247FC8(Owner *self, const Matrix &m, u128 v)
{
    C_006AF058 *p = new (D_00649394) C_006AF058(m, v);
    func_00248674(self->ctx, p);
}
}
