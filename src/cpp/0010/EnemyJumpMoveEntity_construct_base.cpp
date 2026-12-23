#include "game/entity.h"
struct Info {
    s32 a, b;
    f32 height;
    s32 c, d;
    f32 angle;
};
typedef simd::Octaword Name;
struct Obj {
    virtual void f0() throw();
    virtual void f1() throw();
    virtual Obj *find(u128) throw();
    virtual void f3() throw();
    virtual void f4() throw();
    virtual void f5() throw();
    virtual void f6() throw();
    virtual void f7() throw();
    virtual void f8() throw();
    virtual void select(s32) throw();
    virtual void f10() throw();
    virtual void *get() throw();
};
extern "C" {
extern const u128 D_006B9BF0;
Name Octaword_fromText(const char *) throw();
void EntityHandle_constructOrEmpty(void *, Obj *) throw();
u128 func_0044BD80(u128, s32, f32) throw();
s32 EntityHandle_isValid(void *) throw();
s32 func_00276B68(void *, const Name &, s32, s32, f32) throw();
void func_002767F4(void *) throw();
f32 func_002773D4(void *, s32, s32) throw();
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
struct State {
    s32 f0, f4;
    State(Obj *owner) throw() { EntityHandle_constructOrEmpty(this, owner); }
};
struct EnemyJumpMoveEntity : Entity {
    State state;
    u128 vec;
    Info info;
    u128 pos;
    f32 height;
    EnemyJumpMoveEntity(Obj *owner, u128 p, u128 v, Info input);
    virtual void *query(u128 part);
};

EnemyJumpMoveEntity::EnemyJumpMoveEntity(Obj *owner, u128 p, u128 v, Info input)
    : Entity("EnemyJumpMove", 0xB0, Octaword_fromText("EnemyJumpMove"), 4), state(owner)
{
    info = input;
    vec = v;
    Lane(&vec, 1) = input.angle;
    pos = p;
    height = input.height;
    if (EntityHandle_isValid(&state)) {
        Obj *child = owner->find(D_006B9BF0);
        if (child) {
            child->select(1);
            void *data = child->get();
            if (func_00276B68(data, Octaword_fromText("zak_gnd_nrm_jump1_o"), 1, 0, 0.0f))
                func_002767F4(data);
            func_002773D4(data, 0, 0);
        }
    }
}
