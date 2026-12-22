/* Constructor of a configurable actor: copies its settings, loads the model, and builds the state machine
   named by the settings. Layouts are inferred from the copies, allocation sizes and calls. */
#include "common.h"

inline void *operator new(unsigned, void *p) { return p; }

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: the VU constant has xyz zero and w one. */
register v4sf vz asm("vf0");

struct Name;
struct Matrix;
struct Entry;
struct Self;
struct Machine;
struct State;
/* matching device: these prototypes name the structures of this file. Some definitions elsewhere use plain words
   for the same arguments and results. */
extern "C" {
void func_00441F40(Matrix *);
void func_0035AB88(Name *, const char *);
void func_00379864(Entry *);
void func_0037A6DC(f32 *, f32);
void func_00378AEC(Machine *, void *);
void func_00378100(State *, const Name &);
void func_00378820(Machine *, State *);
}

struct Key { union { u128 q[2]; char text[32]; }; };
struct Name : Key {
    Name() { q[0] = 0; q[1] = 0; }
    Name(const char *text) { func_0035AB88(this, text); }
    Name(const Key &n) { q[0] = n.q[0]; q[1] = n.q[1]; }
};

static inline s32 equal(u128 a, u128 b)
{
    u128 mask = (u128)__builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)__builtin_mips5900_pceqw((v4si)a, (v4si)b));
    u64 lanes = ~(u64)mask;
    s32 same;
    /* matching device: turn the inverted lane mask into a flag. */
    __asm__("sltiu %0,%1,1" : "=r"(same) : "r"(lanes));
    return same;
}
static inline s32 equalPlain(u128 a, u128 b)
{
    u128 mask = (u128)__builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)__builtin_mips5900_pceqw((v4si)a, (v4si)b));
    u64 lanes = ~(u64)mask;
    u64 flag = lanes == 0;
    s32 same;
    /* matching device: the compiler's own compare, kept apart from the branch by an empty barrier. This gives
       the compare one more step in the schedule than the instruction above. */
    __asm__("" : "=r"(same) : "0"(flag));
    return same;
}

struct Vec4 { u128 q; };
struct Matrix {
    Vec4 r[4];
    Matrix() { func_00441F40(this); }
};
struct Entry {
    Vec4 pos, turn, scale, rest[4];
    Entry() { func_00379864(this); }
};
struct Timer {
    f32 value;
    Timer(f32 v) { func_0037A6DC(&value, v); }
};

static inline Matrix Identity() __attribute__((always_inline));
static inline Matrix Identity()
{
    Matrix m;
    u128 z = 0;
    u128 r3 = (u128)__builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((v2di)r3, (v2di)z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.r[3].q = r3;
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    return Matrix(m);
}
static inline Matrix Translate(u128 t)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    u128 z = 0;
    u128 r3 = (u128)__builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((v2di)r3, (v2di)z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.r[3].q = (u128)w;
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    return Matrix(m);
}
static inline u128 Pair(f32 lo, f32 hi)
{
    u128 r;
    /* matching device: pack two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}
static inline u128 Splat(f32 v)
{
    u128 xy = Pair(v, v), zw = Pair(v, v);
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Model;
struct Skeleton;
struct Registry;
/* matching device: these prototypes name the structures of this file. Some definitions elsewhere use plain words
   for the same arguments and results. */
extern "C" {
extern const char D_0071B040[], D_0071B050[], D_0071B060[], D_0071B078[], D_0071B080[], D_0071B088[], D_0071B098[],
    D_0071B0A8[], D_0071B0B8[], D_0071B0C8[], D_0071B0E0[], D_0071B0F0[], D_0071B100[], D_0071B110[], D_0071B120[],
    D_0071B130[], D_0071B140[], D_0071B148[], D_0071B158[], D_0071B160[], D_0071B168[], D_0071B170[], D_0071B180[],
    D_0071B190[], D_0071B198[], D_0071B1A8[], D_0071B1C0[], D_0071B1D0[], D_0071B1D8[], D_0071B1E8[];
extern const char D_006B5FE0[], D_006B6520[], D_006B6018[], D_006B64E8[], D_006B6168[], D_006B6130[], D_006B61A0[],
    D_006B61D8[], D_006B6050[], D_006B60F8[], D_006B6248[], D_006B6210[], D_006B60C0[], D_006B6088[], D_006B6280[],
    D_006B6398[], D_006B6328[], D_006B6360[], D_006B62B8[], D_006B62F0[], D_006B63D0[], D_006B6408[], D_006B6440[],
    D_006B6478[], D_006B64B0[];
extern u128 D_0071B030;
void func_0020AE70(void *, const char *, s32, const Key *, s32);
void func_0037D5C0(void *);
void func_00375FA4(void *);
void func_00381CCC(void *, Self *);
void func_0037C384(Self *);
f32 func_0037B960(const char *, f32);
Entry func_00379B9C(Key, s32);
void *func_00281870();
void *func_0028197C(void *, const Name &);
Model *func_0027F8CC(void *, const Key *, const Matrix *, bool);
const Matrix *func_0037A1CC(const Entry *);
void func_00267F8C(Model *, const Matrix *);
void *func_0023F4A0();
void func_0023F6C4(void *, const Key *, Model *);
void *func_002410F8();
void func_00241200(void *, const Key *, Model *);
void func_0023C3D8(Skeleton *, const Key *);
f32 func_0023CAE8(Skeleton *, s32);
void func_0025EA14(s32 *, s32);
void func_005FD284(void *);
void func_005FCC20(void *);
void func_005FEB50(void *, Self *);
void func_00602164(void *);
Registry *func_0037D348();
void func_0037CA4C(void *, Self *);
void func_003851B8(void *, const Key &);
void *func_00271710();
void *func_002716BC();
s32 func_003713F8(void *, const Key *);
}

#define NEW(T) new (::operator new(sizeof(T))) T

/* A machine holds states by name. Each state starts with its table and name. */
struct Machine {
    void *head;
    Machine(void *owner) { func_00378AEC(this, owner); }
    void add(State *s) { func_00378820(this, s); }
};
struct State {
    const void *vt;
    u8 pad[0x3C];
    State(const Name &name) { func_00378100(this, name); }
};

struct Params {
    Key n00, owner, place, bone, state;
    u8 padA0[0x20];
    Key model, clip;
    u8 pad100[0x60];
    bool unitScale;
    u8 pad161[0x16F];
    bool extraState;
    u8 pad2D1[0x9F];
    u8 shared; bool b371, early, late;
    u8 pad374[0x1AC];
    Key effect;
    u8 pad540[0x50];
};
struct Skeleton;
struct Model { u8 pad[0x30]; u8 b30, b31, b32; u8 pad33[0xC9]; Skeleton *skeleton; };
struct Lock { u32 w[2]; Lock() { func_0037D5C0(this); } };
struct List { u32 w[2]; List() { func_00375FA4(this); } };
struct Tracker { u32 w[2]; Tracker(Self *owner) { func_00381CCC(this, owner); } };
struct Object {
    const void *vt;
    u8 pad4[0xC];
    u128 key;
    u8 pad20[0x10];
    Vec4 position;
    u8 pad40[0x20];
};
#define NAME_TEST(test, field) \
    bool test(const Name &n) const { return equal(params.field.q[0], n.q[0]) && equal(params.field.q[1], n.q[1]); }
struct Base {
    const void *vt;
    u8 pad4[0xC];
    Key key;
    Vec4 position;
    u8 pad40[0x20];
    Base(const char *type, s32 size, const Key *name) { func_0020AE70(this, type, size, name, 5); vt = D_006B5FE0; }
};
static inline f32 Same(f32 v) { return v; }
struct Self : Base {
    Params params;
    const void *controlVt;
    bool ready;
    /* matching device: a small pair whose second word is set first. */
    struct Pair32 { s32 a, b; Pair32(s32 x, s32 y) { b = y; a = x; } } w5F8;
    f32 f600;
    bool b604, b605;
    f32 speed;
    bool b60C;
    Vec4 pos, turn, scale;
    Machine *model_states, *states, *extra_states;
    Model *model;
    Timer timer;
    Entry entry;
    Matrix m6D0;
    f32 length;
    Matrix last, world;
    Entry start;
    s32 w810;
    Matrix m820;
    s32 w860;
    Lock lock;
    void *link;
    s32 w870, w874, w878, w87C;
    bool b880;
    s32 w884;
    Name n890;
    s32 w8B0;
    List o8B4;
    void *effect;
    s32 w8C0, w8C4;
    Tracker o8C8;
    Self(const Params *p) __attribute__((always_inline));
    bool noEffect() const { return equal(params.effect.q[0], 0) && equal(params.effect.q[1], 0); }
    bool isPlace(const Name &n) const { return equalPlain(params.place.q[0], n.q[0]) && equalPlain(params.place.q[1], n.q[1]); }
    NAME_TEST(isBone, bone)
    NAME_TEST(isModel, model)
    NAME_TEST(isClip, clip)
    NAME_TEST(isState, state)
};
struct Table { void *pad[2]; void *(*find)(void *, u128); };
struct Registry { Table *vt; };


/* The states. Their constructors are inlined into the factory below. */
#define PLAIN_STATE(type, table) \
    struct type : State { type(const Name &name) : State(name) { vt = table; } }
PLAIN_STATE(Idle, D_006B64E8);
PLAIN_STATE(StateB098, D_006B6168);
PLAIN_STATE(StateB0A8, D_006B6130);
PLAIN_STATE(StateB0C8, D_006B61D8);
PLAIN_STATE(StateB100, D_006B6248);
PLAIN_STATE(StateB110, D_006B6210);

struct ModelState : State {
    s32 count; u8 pad44[0xC];
    ModelState(const Name &name) : State(name) { vt = D_006B6018; count = 0; }
};
struct StateB0B8 : State {
    Machine *machine, *w44, *w48; f32 timer; u8 pad50[0x10];
    StateB0B8(const Name &name) : State(name)
    {
        vt = D_006B61A0;
        w44 = 0;
        w48 = 0;
        func_0037A6DC(&timer, 0.0f);
        machine = NEW(Machine)(this);
        {
            State *s = NEW(StateB0C8)(Name(D_0071B0C8));
            func_00378820(machine, s);
        }
    }
};
struct StateB0E0 : State {
    f32 f40; u8 pad44[0xC];
    StateB0E0(const Name &name) : State(name) { vt = D_006B6050; f40 = 1.5707964f; }
};
struct StateB0F0 : State {
    bool b40; s32 w44; s32 w48; s32 w4C;
    StateB0F0(const Name &name) : State(name) { vt = D_006B60F8; b40 = false; w44 = 0; w48 = 0; }
};
struct StateB120 : State { u8 pad40[0x10]; StateB120(const Name &name) : State(name) { vt = D_006B60C0; } };
struct StateB130 : State { u8 pad40[0x10]; StateB130(const Name &name) : State(name) { vt = D_006B6088; } };
struct StateB140 : State {
    f32 timer; u8 pad44[0xC];
    StateB140(const Name &name) : State(name) { vt = D_006B6280; func_0037A6DC(&timer, 0.0f); }
};
struct StateB158 : State {
    Machine *w40; f32 timer; u8 pad48[0x28]; Machine *w70; u8 pad74[0xC];
    StateB158(const Name &name) : State(name) { vt = D_006B6398; w40 = 0; func_0037A6DC(&timer, 0.0f); w70 = 0; }
};
struct StateB168 : State {
    f32 timer; u8 pad44[0xC];
    StateB168(const Name &name) : State(name) { vt = D_006B6360; func_0037A6DC(&timer, 0.0f); }
};
struct StateB160 : State {
    f32 time, limit; Machine *machine; u8 pad4C[4];
    StateB160(const Name &name) : State(name)
    {
        vt = D_006B6328;
        func_0037A6DC(&time, 0.0f);
        func_0037A6DC(&limit, 0.0f);
        machine = NEW(Machine)(this);
        {
            State *s = NEW(StateB168)(Name(D_0071B168));
            func_00378820(machine, s);
        }
        limit = Timer(100.0f).value;
    }
};
struct StateB180 : State {
    f32 timer; u8 pad44[0xC];
    StateB180(const Name &name) : State(name) { vt = D_006B62F0; func_0037A6DC(&timer, 0.0f); }
};
struct StateB170 : State {
    f32 time, limit; Machine *machine; u8 pad4C[4];
    StateB170(const Name &name) : State(name)
    {
        vt = D_006B62B8;
        func_0037A6DC(&time, 0.0f);
        func_0037A6DC(&limit, 0.0f);
        machine = NEW(Machine)(this);
        {
            State *s = NEW(StateB180)(Name(D_0071B180));
            func_00378820(machine, s);
        }
        limit = Timer(100.0f).value;
    }
};
struct StateB1A8 : State {
    bool b40; f32 timer; u8 pad48[8];
    StateB1A8(const Name &name) : State(name) { vt = D_006B6408; func_0037A6DC(&timer, 0.0f); b40 = false; }
};
struct StateB198 : State {
    Machine *machine; u8 pad44[0xC];
    StateB198(const Name &name) : State(name)
    {
        vt = D_006B63D0;
        machine = NEW(Machine)(this);
        {
            State *s = NEW(StateB1A8)(Name(D_0071B1A8));
            func_00378820(machine, s);
        }
    }
};
struct StateB1D0 : State {
    bool b40; s32 w44; u8 pad48[8];
    StateB1D0(const Name &name) : State(name) { vt = D_006B6478; b40 = false; w44 = 0; }
};
struct StateB1C0 : State {
    Machine *machine, *w44; u8 pad48[8];
    StateB1C0(const Name &name) : State(name)
    {
        vt = D_006B6440;
        w44 = 0;
        machine = NEW(Machine)(this);
        {
            State *s = NEW(StateB1D0)(Name(D_0071B1D0));
            func_00378820(machine, s);
        }
    }
};
struct StateB1D8 : State {
    s32 w40; s32 w44; bool b48; u8 pad4C[4];
    StateB1D8(const Name &name) : State(name) { vt = D_006B64B0; w44 = 0; w40 = 0; b48 = true; }
};
/* These four have constructors of their own elsewhere. */
struct StateB148 { u8 data[0x130]; StateB148() { func_005FD284(this); } };
struct StateB190 { u8 data[0x80]; StateB190() { func_005FCC20(this); } };
struct StateB1E8 { u8 data[0x70]; StateB1E8(Self *owner) { func_005FEB50(this, owner); } };
struct ExtraState { u8 data[0x1A0]; ExtraState() { func_00602164(this); } };
struct Effect { u8 data[0x30]; Effect(const Key &name) { func_003851B8(this, name); } };

inline Self::Self(const Params *p)
    : Base(D_0071B040, 0x8D0, &p->owner), params(*p), controlVt(D_006B6520), ready(false), w5F8(9, 9), f600(Same(0.0f)),
      b604(false), b605(false), speed(1.0f), b60C(false), model(0), timer(0.0f), m6D0(Identity()),
      length(0.0f), w810(0), m820(Identity()), w860(0), link(0), w870(0), w874(0), w878(0), w87C(0), b880(false),
      w884(0), w8B0(0), effect(0), w8C0(0), w8C4(0), o8C8(this)
{
}

extern "C" void func_005FA378(Self *self, const Params *p)
{
    new (self) Self(p);
    func_0037C384(self);
    self->speed = func_0037B960(D_0071B050, self->speed);
    {
        Matrix none = Identity();
        self->last = none;
        self->world = none;
    }
    if (!(self->isPlace(Name()))) {
        self->entry = func_00379B9C(self->params.place, 0);
    } else if (!(self->isBone(Name()))) {
        self->entry = func_00379B9C(self->params.bone, 1);
    } else {
        self->entry.pos.q = (u128)vz;
        self->scale.q = Splat(0.0f);
    }
    self->world = Translate(self->entry.pos.q);
    self->position = self->entry.pos;
    self->pos = self->entry.pos;
    self->turn = self->entry.turn;
    self->scale = self->entry.scale;
    self->model_states = NEW(Machine)(self);
    {
            State *s = NEW(ModelState)(Name(D_0071B060));
            func_00378820(self->model_states, s);
        }
    const Key *model = &self->params.model;
    if (!(self->isModel(Name()))) {
        Matrix place = Identity();
        void *registry = func_00281870();
        self->model = func_0027F8CC(func_0028197C(registry, Name(D_0071B078)), model, &place, self->params.shared != 0);
        func_00267F8C(self->model, func_0037A1CC(&self->entry));
        self->model->b32 = 0;
        self->model->b30 = 0;
        func_0023F6C4(func_0023F4A0(), model, self->model);
        func_00241200(func_002410F8(), model, self->model);
        const Key *clip = &self->params.clip;
        if (!(self->isClip(Name()))) {
            Skeleton *skeleton = self->model->skeleton;
            func_0023C3D8(skeleton, clip);
            self->length = func_0023CAE8(skeleton, 0);
            func_00267F8C(self->model, func_0037A1CC(&self->entry));
        }
    }
    func_0025EA14(&self->w870, 2);
    self->states = NEW(Machine)(self);
    if (self->isState(Name()) || self->isState(Name(D_0071B080))) {
        State *s = NEW(Idle)(Name(D_0071B080));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B098))) {
        State *s = NEW(StateB098)(Name(D_0071B098));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B0A8))) {
        State *s = NEW(StateB0A8)(Name(D_0071B0A8));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B0B8))) {
        State *s = NEW(StateB0B8)(Name(D_0071B0B8));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B0E0))) {
        State *s = NEW(StateB0E0)(Name(D_0071B0E0));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B0F0))) {
        State *s = NEW(StateB0F0)(Name(D_0071B0F0));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B100))) {
        State *s = NEW(StateB100)(Name(D_0071B100));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B110))) {
        State *s = NEW(StateB110)(Name(D_0071B110));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B120))) {
        State *s = NEW(StateB120)(Name(D_0071B120));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B130))) {
        State *s = NEW(StateB130)(Name(D_0071B130));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B140))) {
        State *s = NEW(StateB140)(Name(D_0071B140));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B148))) {
        StateB148 *s = NEW(StateB148);
        self->link = s->data + 0x4C;
        func_00378820(self->states, (State *)s);
    } else if (self->isState(Name(D_0071B158))) {
        State *s = NEW(StateB158)(Name(D_0071B158));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B160))) {
        State *s = NEW(StateB160)(Name(D_0071B160));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B170))) {
        State *s = NEW(StateB170)(Name(D_0071B170));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B190))) {
        State *s = (State *)NEW(StateB190);
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B198))) {
        State *s = NEW(StateB198)(Name(D_0071B198));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B1C0))) {
        State *s = NEW(StateB1C0)(Name(D_0071B1C0));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B1D8))) {
        self->speed = 0.0f;
        State *s = NEW(StateB1D8)(Name(D_0071B1D8));
        func_00378820(self->states, s);
    } else if (self->isState(Name(D_0071B1E8))) {
        State *s = (State *)NEW(StateB1E8)(self);
        func_00378820(self->states, s);
        Registry *r = func_0037D348();
        func_0037CA4C(r->vt->find(r, D_0071B030), self);
    }
    if (self->params.unitScale)
        self->entry.scale.q = Splat(1.0f);
    self->extra_states = NEW(Machine)(self);
    if (self->params.extraState)
        {
            State *s = (State *)NEW(ExtraState);
            func_00378820(self->extra_states, s);
        }
    if (!self->noEffect()) {
        Key name;
        Name unused(D_0071B088);
        name.q[0] = self->params.effect.q[0];
        name.q[1] = self->params.effect.q[1];
        self->effect = NEW(Effect)(name);
    } else {
        self->effect = 0;
    }
    u8 found;
    if (self->params.early)
        found = func_003713F8(func_00271710(), &self->key);
    else if (self->params.late)
        found = func_003713F8(func_002716BC(), &self->key);
    else
        return;
    if (found)
        { self->b605 = true; self->ready = true; }
}
