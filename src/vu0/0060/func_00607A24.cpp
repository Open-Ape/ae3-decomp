/* matching device: -mvu0-use-vf1-vf31 enables the VU0 moves in the translation matrix. */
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

/* Layouts inferred from the calls and field accesses. Names are guesses. */
struct Self;
struct Model {
    u8 pad[0xFC];
    s32 id;
};
struct State {
    const void *table;
    u8 pad4[0x3C];
    s32 count;
    u8 pad44[0xC];
};
struct Machine { void *data; };
struct Transform { s128 position, rotation; u8 pad20[0x50]; };
struct Self {
    const void *table;
    u8 pad4[0x2C];
    s128 position;
    u8 pad40[0x18];
    Machine *machine;
    const void *listener;
    bool hidden;
    s32 from, to;
    f32 blend;
    bool visible;
    Model *model;
    u8 pad78[8];
    Name key;
    Block matrix;
    f32 frame;
    u8 padE4[4];
    f32 size;
    u8 padEC[4];
    s128 origin;
    f32 speed, elapsed;
    Model *second;
    u8 pad10C[4];
    Transform transform;
    f32 timer, low, high;
    u8 pad18C[4];
    Name joint, target;
    Rows previous;
    u8 pad210[0x10];
    u8 history[0x290];
    Rows extra;
    s32 state, step;
    u8 pad4F8[8];
    s32 first, last;
    u8 pad508[8];
};

extern "C" {
extern const Name D_0071BDD0, D_0071BDF0; /* default */
extern const char D_0071BE10[]; /* RollerHandle */
extern const char D_0071BE20[];
extern const char D_006B6978[], D_006B69B0[], D_006B69C8[];
void func_0020AE70(Self *, const char *, u32, void *, s32);
void func_00441F40(void *);
void func_00441F70(void *, const void *, const void *);
Block *func_00359E74(Block *, s128);
void func_00379864(Transform *);
void func_0037A1CC(Transform *);
void func_0037A6DC(f32 *, f32);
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
void func_00378AEC(Machine *, Self *);
void func_0035AB88(Name *, const char *);
void func_00378100(State *, const Name &);
void func_00378820(Machine *, State *);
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

static inline void construct(Self *self, void *owner, const Name *key, f32 blend)
{
    func_0020AE70(self, D_0071BE10, sizeof(Self), owner, 5);
    self->table = D_006B6978;
    self->listener = D_006B69B0;
    self->hidden = false;
    self->from = self->to = 9;
    self->blend = blend;
    self->visible = false;
    self->key = *key;
}

extern "C" void func_00607A24(Self *self, void *owner, const Name *body, const Name *cover, const Name *key,
                              s128 position, s128 rotation, Name target, Name joint, f32 size, f32 speed, f32 low,
                              f32 high)
{
    construct(self, owner, key, 0.0f);
    Matrix moved = translate(position);
    Block turned = rotate(rotation);
    multiply(&self->matrix, moved, turned);
    Matrix rows;
    self->size = size;
    self->speed = speed;
    self->elapsed = 0.0f;
    func_00379864(&self->transform);
    func_0037A6DC(&self->timer, 0.0f);
    self->low = low;
    self->high = high;
    identity(rows);
    self->previous.x = rows.x;
    self->previous.y = rows.y;
    self->previous.z = rows.z;
    self->previous.w = (s128)rows.w;
    func_004432CC(self->history);
    func_00441F40(&rows);
    {
        s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
        s128 y = m2c_ee_pcpyud(w, 0);
        s128 x = m2c_ee_prot3w(y);
        s128 z = m2c_ee_prot3w(x);
        /* matching device: clear the field before the vector stores of the scratch rows. */
        self->first = 0;
        rows.w = (Vec)w;
        *(Vec *)&rows.x = (Vec)x;
        *(Vec *)&rows.y = (Vec)y;
        *(Vec *)&rows.z = (Vec)z;
        self->extra.x = x;
        self->extra.y = y;
        self->extra.z = z;
        self->extra.w = w;
    }
    self->target = target;
    self->joint = joint;
    self->last = 0;
    self->position = self->origin = position;

    self->model = func_0027F8CC(func_0028197C(func_00281870(), Name(D_0071BDD0)), body, &self->matrix, 0);
    func_00267F8C(self->model, &self->matrix);
    func_00241200(func_002410F8(), body, self->model);
    if (!isEmpty(cover)) {
        self->second = func_0027F8CC(func_0028197C(func_00281870(), Name(D_0071BDF0)), cover, &self->matrix, 0);
        func_00267F8C(self->second, &self->matrix);
        func_00241200(func_002410F8(), cover, self->second);
        func_0023F6C4(func_0023F4A0(), cover, self->second);
    } else {
        self->second = 0;
    }
    self->transform.position = position;
    self->transform.rotation = rotation;
    func_0037A1CC(&self->transform);
    self->frame = 0.0f;
    s32 id = self->model->id;
    func_0023C3D8(id, &self->key);
    func_0023C898(id, self->frame);
    Machine *machine = (Machine *)::operator new(sizeof(Machine));
    func_00378AEC(machine, self);
    self->machine = machine;
    State *state = (State *)::operator new(sizeof(State));
    Name name;
    func_0035AB88(&name, D_0071BE20);
    func_00378100(state, name);
    state->count = 0;
    state->table = D_006B69C8;
    func_00378820(self->machine, state);
    self->state = 0;
    self->step = 0;
}
