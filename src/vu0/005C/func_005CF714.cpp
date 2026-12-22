/* Constructor of a placed model with an optional listener: loads the model by name, applies
 * its start clip and registers it under that name.
 * Built with -mvu0-use-vf1-vf31 for the identity matrices from vf0. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the basis vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

typedef m2c_ee_v2di V2;
typedef m2c_ee_v4si V4;

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 q[2]; };
/* matching device: the vector members order the zero stores behind the first comparison. */
struct EmptyName {
    mutable V4 q[2];
    enum FirstHalf { kFirstHalf };
    EmptyName(FirstHalf) { q[0] = (V4)(s128)0; }
    EmptyName() { q[0] = (V4)(s128)0; q[1] = (V4)(s128)0; }
};

static inline bool Same(s128 a, s128 b)
{
    u64 mask = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 r;
    /* matching device: reduce the packed comparison to one flag. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(mask));
    return r;
}

struct Matrix;
extern "C" void func_00441F40(Matrix *) throw();

enum Raw { kRaw };
struct Matrix {
    s128 row[4];
    Matrix() { func_00441F40(this); }
    Matrix(Raw) {}
};

/* Layouts inferred from the parameter copy and the callees. Names are guesses. */
struct Listener { void (**vt)(Listener *, void *); };
struct Skeleton;
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };
struct Placement { s128 q[2]; };
struct Params {
    Placement pose;
    u8 pad20[0x50];
    Name owner, model;
    u8 padB0[0x20];
    Name clip;
    Placement start;
    Listener *listener;
    u8 pad114[0xC];
    Name bone;
};
struct Event { Placement start; Model *model; };
struct Self {
    const void *vt;
    u8 pad4[0x54];
    f32 age;
    Params params;
    Model *model;
    Event event;
    Matrix change, world;
    s32 ticks;
    u8 clip[8];
    bool active;
    s32 state;

    bool HasNoModel(const EmptyName &k) const { return Same(params.model.q[0], (s128)k.q[0]) && Same(params.model.q[1], (s128)k.q[1]); }
    /* Marks the object active, takes over the start placement and tells whether a clip is named.
     * matching device: the memory operands and the tied zero fix the order of the stores
     * around the first half of the empty-name test. */
    bool Start(const EmptyName &none)
    {
        u64 mask = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(params.clip.q[0], 0));
        s128 low = params.start.q[0];
        __asm__("nor %0,$0,%1" : "=r"(mask) : "r"(mask), "m"(none.q[0]));
        none.q[1] = (V4)(s128)0;
        s32 first;
        __asm__("sltiu %0,%1,1" : "=r"(first)
                : "r"(mask), "m"(none.q[1]), "m"(active), "m"(state), "m"(params.pose.q[0]), "m"(params.pose.q[1]));
        active = true;
        s128 high = params.start.q[1];
        params.pose.q[0] = low;
        params.pose.q[1] = high;
        s32 same;
        __asm__("daddu %0,$0,$0" : "=r"(same)
                : "m"(params.pose.q[0]), "m"(params.pose.q[1]), "m"(state), "m"(active));
        state = 0;
        if (first)
            same = Same(params.clip.q[1], 0);
        return (same ^ 1) != 0;
    }
};

extern "C" {
extern const char D_00717470[], D_00717480[], D_006B48D8[];
void func_0020AE70(Self *, const char *, u32, const Name *, s32) throw();
void func_0037A6DC(f32 *, f32) throw();
void *func_00281870() throw();
Name func_0035AB88(const char *) throw();
s32 func_0028197C(void *, const Name &) throw();
Model *func_0027F8CC(s32, const Name *, const Matrix *, s32) throw();
void func_0037D5C0(void *) throw();
void func_0023C3D8(Skeleton *, const Name *) throw();
void *func_0023F4A0() throw();
void func_0023F6C4(void *, const Name *, Model *) throw();
void *func_002410F8() throw();
void func_00241200(void *, const Name *, Model *) throw();
void func_005CF714(Self *self, const Params *p);
}

void func_005CF714(Self *self, const Params *p)
{
    func_0020AE70(self, D_00717470, sizeof(Self), &p->owner, 5);
    self->vt = D_006B48D8;
    func_0037A6DC(&self->age, 0.0f);
    self->params = *p;
    /* One zero is shared by the three identity matrices below. Each is built in a scratch copy too. */
    V2 zero = (V2)(s128)0;
    {
        Matrix place(kRaw);
        {
            Matrix scratch;
            V2 w = __builtin_mips5900_pcpyud(zero, (V2)__builtin_mips5900_prot3w((V4)unit));
            V2 y = __builtin_mips5900_pcpyud(w, zero);
            V4 x = __builtin_mips5900_prot3w((V4)y);
            V4 z = __builtin_mips5900_prot3w(x);
            scratch.row[1] = (s128)y;
            scratch.row[3] = (s128)w;
            scratch.row[0] = (s128)x;
            scratch.row[2] = (s128)z;
            place.row[3] = (s128)w;
            place.row[1] = (s128)y;
            place.row[0] = (s128)x;
            place.row[2] = (s128)z;
        }
        void *registry = func_00281870();
        Model *model = func_0027F8CC(func_0028197C(registry, func_0035AB88(D_00717480)), &self->params.model, &place, 0);
        self->model = model;
        s128 low = p->start.q[0];
        s128 high = p->start.q[1];
        self->event.start.q[1] = high;
        self->event.start.q[0] = low;
        self->event.model = model;
    }
    {
        Matrix scratch;
        V2 w = __builtin_mips5900_pcpyud(zero, (V2)__builtin_mips5900_prot3w((V4)unit));
        V2 y = __builtin_mips5900_pcpyud(w, zero);
        V4 x;
        V4 z;
        /* matching device: the row operands keep the remaining stores behind the last move. */
        __asm__("prot3w %0,%1" : "=r"(x) : "r"(y));
        self->change.row[1] = (s128)y;
        __asm__("prot3w %0,%1" : "=r"(z) : "r"(x), "m"(self->change.row[1]), "m"(self->change.row[3]), "m"(scratch.row[3]));
        scratch.row[3] = (s128)w;
        scratch.row[0] = (s128)x;
        scratch.row[1] = (s128)y;
        scratch.row[2] = (s128)z;
        self->change.row[3] = (s128)w;
        self->change.row[0] = (s128)x;
        self->change.row[2] = (s128)z;
    }
    {
        Matrix scratch;
        V2 w = __builtin_mips5900_pcpyud(zero, (V2)__builtin_mips5900_prot3w((V4)unit));
        s128 y = (s128)__builtin_mips5900_pcpyud(w, zero);
        s128 x = m2c_ee_prot3w(y);
        s128 z;
        /* matching device: same store order as above. */
        self->world.row[1] = (s128)y;
        __asm__("prot3w %0,%1" : "=&r"(z) : "r"(x), "m"(self->world.row[1]), "m"(self->world.row[3]), "m"(scratch.row[3]), "m"(scratch.row[1]));
        scratch.row[3] = (s128)w;
        scratch.row[0] = (s128)x;
        scratch.row[1] = (s128)y;
        scratch.row[2] = (s128)z;
        self->world.row[2] = (s128)z;
        self->world.row[3] = (s128)w;
        self->world.row[0] = (s128)x;
    }
    self->ticks = 0;
    func_0037D5C0(self->clip);
    const Name *clip = &self->params.clip;
    if (self->Start(EmptyName(EmptyName::kFirstHalf)))
        func_0023C3D8(self->model->skeleton, clip);
    if (self->model) {
        if (!self->HasNoModel(EmptyName())) {
            func_0023F6C4(func_0023F4A0(), &self->params.model, self->model);
            func_00241200(func_002410F8(), &self->params.model, self->model);
        }
    }
    Listener *listener = self->params.listener;
    if (listener)
        listener->vt[0](listener, &self->event);
}
