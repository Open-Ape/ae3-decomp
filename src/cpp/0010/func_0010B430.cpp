#include "common.h"
struct Info {
    s32 a, b;
    f32 height;
    s32 c, d;
    f32 angle;
};
struct Name {
    u128 a, b;
};
struct Obj {
    virtual void f0();
    virtual void f1();
    virtual Obj *find(u128);
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void select(s32);
    virtual void f10();
    virtual void *get();
};
extern "C" {
extern const u128 D_006B9BF0;
Name func_0035AB88(const char *) throw();
void func_0020B2FC(void *, Obj *) throw();
u128 func_0044BD80(u128, s32, f32) throw();
s32 func_0020B470(void *) throw();
s32 func_00276B68(void *, const Name &, s32, s32, f32) throw();
void func_002767F4(void *) throw();
void func_002773D4(void *, s32, s32) throw();
}
/* The component selector occupies a word beside the vector pointer. */
struct Lane {
    u128 *vec;
    enum Axis { X, Y, Z, W } axis;
    Lane(u128 *v, s32 i) : vec(v), axis(static_cast<Axis>(i)) {}
    void operator=(f32 f)
    {
        u128 &r = *vec;
        r = func_0044BD80(r, axis, f);
    }
};
struct B_0020AE70 {
    B_0020AE70(const char *kind, s32 size, const Name &n, s32 z) throw();
    virtual void key();
    u8 pad04[0x54];
};
struct State {
    s32 f0, f4;
    State(Obj *owner) throw() { func_0020B2FC(this, owner); }
};
struct C_006A3460 : B_0020AE70 {
    State state;
    u128 vec;
    Info info;
    u128 pos;
    f32 height;
    C_006A3460(Obj *owner, u128 p, u128 v, Info input);
    virtual void key();
};

C_006A3460::C_006A3460(Obj *owner, u128 p, u128 v, Info input)
    : B_0020AE70("EnemyJumpMove", 0xB0, func_0035AB88("EnemyJumpMove"), 4), state(owner)
{
    info = input;
    vec = v;
    Lane(&vec, 1) = input.angle;
    pos = p;
    height = input.height;
    if (func_0020B470(&state)) {
        Obj *child = owner->find(D_006B9BF0);
        if (child) {
            child->select(1);
            void *data = child->get();
            if (func_00276B68(data, func_0035AB88("zak_gnd_nrm_jump1_o"), 1, 0, 0.0f))
                func_002767F4(data);
            func_002773D4(data, 0, 0);
        }
    }
}
