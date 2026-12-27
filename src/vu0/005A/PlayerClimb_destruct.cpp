// PlayerClimb_destruct (D2/D1), PlayerClimb_delete (D0).
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: use the VU constant vector */
register v4sf vz asm("vf0");

struct Matrix {
    u128 x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct Reset {
    f32 zero;
    v4si first, second, third;
    Matrix matrix;
    s32 value;
    char pad84[12];
    bool a, b;
    f32 time, speed;
};
struct Table {
    virtual void slot0();
    virtual void slot1();
    virtual f32 *get(v4si) throw();
};
struct Data {
    char pad[0x80];
    Table *table;
};
struct Actor { char pad[0x478]; bool flag; };
struct PlayerClimb {
    virtual void key();
    virtual ~PlayerClimb() throw();
    char pad4[0x1C];
    Actor *owner;
    char pad24[0x10];
    Reset *state;
    Data *data;
    bool flag;
    char pad3D[0x13];
    void *member;
};
extern "C" {
extern v4si D_00710FB0, D_00710E20;
extern char PlayerClimbCamera_vtable[], PlayerState_vtable[];
void Timer_set(f32 *, f32) throw();
s128 simd_Vector_make(f32, f32, f32, f32) throw();
void Matrix_construct(Matrix *) throw();
int getTrapSingle() throw();
void PlayerBody_showGadget(Actor *) throw();
void CameraRequest_destruct_base(void **) throw();
void PlayerState_deleteInner(void *) throw();
}
static inline Matrix Identity()
{
    Matrix m;
    Matrix_construct(&m);
    v2di zero = (v2di)(__int128_t)0;
    v2di w = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di y = __builtin_mips5900_pcpyud(w, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    m.w = (u128)(v4si)w;
    m.y = (u128)(v4si)y;
    m.x = (u128)x;
    m.z = (u128)z;
    return Matrix(m);
}

PlayerClimb::~PlayerClimb() throw()
{
    if (data) {
        f32 *v = data->table->get(D_00710FB0);
        f32 tmp;
        Timer_set(&tmp, v[1]);
        v[0] = tmp;
    }
    Reset *p = state;
    if (p) {
        p->zero = 0.0f;
        p->value = 0;
        f32 f = p->zero;
        v4si pos = (v4si)simd_Vector_make(f, f, f, 1.0f);
        p->third = pos;
        p->second = pos;
        p->first = pos;
        p->matrix = Identity();
        p->b = false;
        p->a = false;
        p->time = f;
        p->speed = f;
        if (getTrapSingle())
            p->time = *((Table *)getTrapSingle())->get(D_00710E20);
    }
    owner->flag = true;
    if (!flag)
        PlayerBody_showGadget(owner);
    member = PlayerClimbCamera_vtable;
    CameraRequest_destruct_base(&member);
    *(void **)this = PlayerState_vtable;
    PlayerState_deleteInner(this);
}
