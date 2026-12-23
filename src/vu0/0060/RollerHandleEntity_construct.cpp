/* matching device: -mvu0-use-vf1-vf31 enables the VU0 moves in the translation matrix. */
#include "game/entity/RollerHandleEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

/* matching device: the name halves are 16-byte structs, so their copies only wait for each other and for the
   vector stores of the scratch matrix. */
struct Half { u64 part[2]; } __attribute__((aligned(16)));
struct Name { Half lo, hi; };
struct Matrix {
    s128 x, y, z;
    Vec w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct Block { s128 x, y, z, w; };
typedef Block Rows;

struct Model {
    u8 pad[0xFC];
    s32 id;
};
struct ProhibitState {
    const void *table;
    u8 pad4[0x3C];
    s32 count;
    u8 pad44[0xC];
};
struct Machine { void *data; };
struct Transform { s128 position, rotation; u8 pad20[0x50]; };

extern "C" {
extern const Name D_0071BDD0, D_0071BDF0; /* default */
extern const char D_0071BE10[]; /* RollerHandle */
extern const char D_0071BE20[];
extern const char RollerHandleEntity_vtable[], D_006B69B0[], VProhibitState_vtable[];
void Entity_construct_base(RollerHandleEntity *, const char *, u32, void *, s32);
void func_00441F40(void *);
void func_00441F70(void *, const void *, const void *);
Block *func_00359E74(Block *, s128);
void func_00379864(Transform *);
void func_0037A1CC(Transform *);
void Timer_set(f32 *, f32);
void func_004432CC(void *);
s32 func_00281870();
s32 func_0028197C(s32, const Name &);
Model *func_0027F8CC(s32, const Name *, const Block *, s32);
void func_00267F8C(Model *, const Block *);
s32 func_002410F8();
/* matching device: the definition names only its first parameter. This caller also passes the name and the model. */
void func_00241200(s32, const Name *, Model *);
s32 func_0023F4A0();
void func_0023F6C4(s32, const Name *, Model *);
void func_0023C3D8(s32, const Name *);
void func_0023C898(s32, f32);
void func_00378AEC(Machine *, RollerHandleEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(ProhibitState *, const Name &);
void EntityStateMachine_change(void *, ProhibitState *);
}

static inline Matrix translate(s128 position)
{
    Matrix m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 row = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(row, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

static inline Block rotate(s128 q)
{
    Block m;
    func_00441F40(&m);
    return *func_00359E74(&m, q);
}

static inline void multiply(Block *out, const Matrix &a, const Block &b)
{
    func_00441F40(out);
    func_00441F70(out, &a, &b);
}

static inline void identity(Matrix &m)
{
    func_00441F40(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.w = (Vec)w;
    m.x = x;
    m.z = z;
}

static inline bool isZero(s128 v)
{
    s32 equal;
    /* matching device: reduce the packed comparison to one flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(equal) : "r"(m2c_ee_pceqw(v, 0)));
    return equal;
}

static inline bool isEmpty(const Name *name) { return isZero(*(const s128 *)&name->lo) && isZero(*(const s128 *)&name->hi); }

static inline void construct(RollerHandleEntity *self, void *owner, const Name *key, f32 blend)
{
    Entity_construct_base(self, D_0071BE10, sizeof(RollerHandleEntity), owner, 5);
    *(const void **)self = RollerHandleEntity_vtable;
    self->trigger.vtable = D_006B69B0;
    self->trigger.on = false;
    self->trigger.f08 = self->trigger.f0C = 9;
    self->trigger.amount = blend;
    self->trigger.next = false;
    (Name &)self->animation = *key;
}

extern "C" void RollerHandleEntity_construct(RollerHandleEntity *self, void *owner, const Name *body, const Name *cover,
                              const Name *animation, s128 position, s128 rotation, Name parent, Name parentPoint, f32 f0E8,
                              f32 angle, f32 push, f32 friction)
{
    construct(self, owner, animation, 0.0f);
    Matrix moved = translate(position);
    Block turned = rotate(rotation);
    multiply((Block *)self->placement, moved, turned);
    Matrix rows;
    self->f0E8 = f0E8;
    self->angle = angle;
    self->speed = 0.0f;
    func_00379864((Transform *)&self->transform);
    Timer_set(&self->hitTime, 0.0f);
    self->push = push;
    self->friction = friction;
    identity(rows);
    (*(Rows *)self->world).x = rows.x;
    (*(Rows *)self->world).y = rows.y;
    (*(Rows *)self->world).z = rows.z;
    (*(Rows *)self->world).w = (s128)rows.w;
    func_004432CC(&self->hits);
    func_00441F40(&rows);
    {
        s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
        s128 y = m2c_ee_pcpyud(w, 0);
        s128 x = m2c_ee_prot3w(y);
        s128 z = m2c_ee_prot3w(x);
        /* matching device: clear the field before the vector stores of the scratch rows. */
        self->soundCount = 0;
        rows.w = (Vec)w;
        *(Vec *)&rows.x = (Vec)x;
        *(Vec *)&rows.y = (Vec)y;
        *(Vec *)&rows.z = (Vec)z;
        (*(Rows *)self->secondMatrix).x = x;
        (*(Rows *)self->secondMatrix).y = y;
        (*(Rows *)self->secondMatrix).z = z;
        (*(Rows *)self->secondMatrix).w = w;
    }
    (Name &)self->parent = parent;
    (Name &)self->parentPoint = parentPoint;
    self->sound = 0;
    (s128 &)self->position = (s128 &)self->origin = position;

    self->model = func_0027F8CC(func_0028197C(func_00281870(), Name(D_0071BDD0)), body, (Block *)self->placement, 0);
    func_00267F8C(self->model, (Block *)self->placement);
    func_00241200(func_002410F8(), body, self->model);
    if (!isEmpty(cover)) {
        self->secondModel = func_0027F8CC(func_0028197C(func_00281870(), Name(D_0071BDF0)), cover,
                                          (Block *)self->placement, 0);
        func_00267F8C(self->secondModel, (Block *)self->placement);
        func_00241200(func_002410F8(), cover, self->secondModel);
        func_0023F6C4(func_0023F4A0(), cover, self->secondModel);
    } else {
        self->secondModel = 0;
    }
    ((Transform &)self->transform).position = position;
    ((Transform &)self->transform).rotation = rotation;
    func_0037A1CC((Transform *)&self->transform);
    self->animationTime = 0.0f;
    s32 id = self->model->id;
    func_0023C3D8(id, (Name *)&self->animation);
    func_0023C898(id, self->animationTime);
    Machine *machine = (Machine *)::operator new(sizeof(Machine));
    func_00378AEC(machine, self);
    self->states = machine;
    ProhibitState *state = (ProhibitState *)::operator new(sizeof(ProhibitState));
    Name name;
    Octaword_fromText(&name, D_0071BE20);
    EntityState_construct_base(state, name);
    state->count = 0;
    state->table = VProhibitState_vtable;
    EntityStateMachine_change(*(Machine **)&self->states, state);
    (s32 &)self->boostTime = 0;
    self->stopFrames = 0;
}
