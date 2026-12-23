/*
 * Sets up a stage actor by its name: replaces old names, creates its model or models, adds the parts and motions
 * that belong to the name, and marks what was set up in the actor's flags. Field names are offsets.
 */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 exposes the unit vector in vf0. */
register v4sf vz asm("vf0");

extern "C" void Octaword_fromText(void *, const char *);

struct Name {
    s128 a, b;
    Name() {}
    Name(const char *text) { Octaword_fromText(this, text); }
};

/* matching device: a name copied as vectors, which may alias any field, keeps the model load after the copies. */
struct NameQuads {
    v4si q[2];
};

static inline s32 equal(s128 a, s128 b)
{
    s128 eq = (s128)__builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 result;
    /* matching device: reduce the compare to a flag with the EE instruction sequence. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

static inline bool operator==(const Name &x, const Name &y)
{
    return equal(x.a, y.a) && equal(x.b, y.b);
}

static inline bool operator!=(const Name &x, const Name &y) { return !(x == y); }

struct Matrix {
    s128 x, y, z, w;
};

struct Model {
    u8 pad0[0x32];
    bool field32;
    u8 pad33[0xFC - 0x33];
    s32 fieldFC;
    u8 pad100[0x118 - 0x100];
    s32 field118;
};

struct GameState {
    u8 pad0[0x6C];
    s32 field6C[4];
    s32 field7C;

    /* matching device: integer arithmetic keeps the state address as the first operand of the sum. */
    s32 current() const { return *(const s32 *)((s32)this + (field7C << 2) + 0x6C); }
};

struct StageActor {
    u8 pad0[0x20];
    Name name;
    Model *model;
    Model *model2;
    u8 pad48[8];
    s32 field50;
    s32 field54;
    u8 pad58[0xA4 - 0x58];
    bool fieldA4, fieldA5, fieldA6;
    u8 padA7[5];
    bool fieldAC, fieldAD, fieldAE, fieldAF;
    bool fieldB0, fieldB1, fieldB2, fieldB3;
    f32 fieldB4;

    bool nameIs(const Name &other) const { return equal(name.a, other.a) && equal(name.b, other.b); }
};

extern "C" {
extern GameState D_00649910;
extern const Name D_006EC020, D_006EC040, D_006EC060, D_006EC080, D_006EC0A0, D_006EC0C0, D_006EC0E0;
extern const char D_006EC100[], D_006EC110[], D_006EC120[], D_006EC130[], D_006EC140[], D_006EC150[], D_006EC160[];
extern const char D_006EC170[], D_006EC180[], D_006EC188[], D_006EC198[], D_006EC1A8[], D_006EC1B8[], D_006EC1C0[];
extern const char D_006EC1D0[], D_006EC1E0[], D_006EC1F0[], D_006EC1F8[], D_006EC208[], D_006EC218[], D_006EC228[];
extern const char D_006EC238[], D_006EC248[], D_006EC258[], D_006EC270[], D_006EC288[], D_006EC2A0[], D_006EC2B0[];
extern const char D_006EC2C0[], D_006EC2D0[], D_006EC2E0[], D_006EC2F0[], D_006EC300[], D_006EC310[], D_006EC328[];
extern const char D_006EC338[], D_006EC348[], D_006EC358[], D_006EC368[];
f32 func_00266EC4();
s32 func_00266D04();
const Name &func_00266EB8();
s32 func_00266FA4();
s32 func_0025F0CC();
s32 func_0025F134(s32, StageActor *, s32);
s32 func_00281870();
s32 func_00281994(s32);
void func_00441F40(void *);
Model *func_0027F8CC(s32, const Name &, const Matrix &, s32);
s32 strncmp(const char *, const char *, u32);
s32 func_0023F4A0();
s32 func_0023F6C4(s32, const Name &, Model *);
s32 func_0023C1D8(s32, s32);
s32 func_00268B34(Model *, const Name &);
void func_002812E0(s32, s32);
s128 func_0035A17C(const char *);
void func_00281440(s32, s128, s128);
void func_0026B3FC(Model *, const Name &, s32);
void func_002801EC(s32, Model *);
s32 func_002716BC();
s32 func_003713F8(s32, const Name &);
void func_0026AFD8(Model *, const Name &, const Name &);
void func_0026B4A0(Model *);
void func_002607C4(StageActor *);
}

static inline Matrix Identity()
{
    Matrix m;
    func_00441F40(&m);
    s128 zero = (s128)(__int128_t)0;
    s128 unit = (s128)__builtin_mips5900_prot3w((v4si)vz);
    s128 w = (s128)__builtin_mips5900_pcpyud((v2di)zero, (v2di)unit);
    s128 y = (s128)__builtin_mips5900_pcpyud((v2di)w, (v2di)zero);
    s128 x = (s128)__builtin_mips5900_prot3w((v4si)y);
    s128 z = (s128)__builtin_mips5900_prot3w((v4si)x);
    m.w = w;
    m.y = y;
    m.x = x;
    m.z = z;
    return Matrix(m);
}

/* matching device: the inner packs take the floats straight from general registers. */
static inline s128 PackVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

/* matching device: always inlined. */
static inline s32 SelectedKind() __attribute__((always_inline));
static inline s32 SelectedKind()
{
    s32 kind;
    GameState *state = &D_00649910;
    switch (func_00266D04()) {
    case 0:
        kind = 0;
        break;
    case 1:
        kind = 2;
        break;
    case 2:
        kind = 1;
        break;
    default:
        kind = state->current();
        if (kind != 1 && kind != 2)
            kind = 1;
        break;
    }
    return kind;
}

void func_002607C4(StageActor *self)
{
    const Name &name = self->name;
    self->fieldB4 = func_00266EC4();
    if (self->nameIs(Name(D_006EC100)))
        self->name = Name(D_006EC110);
    if (self->nameIs(Name(D_006EC120)))
        self->name = Name(D_006EC130);
    if (self->nameIs(Name(D_006EC140)))
        self->name = Name(D_006EC150);
    if (self->nameIs(Name(D_006EC160)))
        self->name = Name(D_006EC170);

    self->field54 = func_0025F134(func_0025F0CC(), self, self->field50);
    s32 set = func_00281994(func_00281870());
    Model *model = func_0027F8CC(set, name, Identity(), 0);
    self->model = model;
    model->field118 = 2;

    if (strncmp((const char *)&name, D_006EC180, 3) == 0) {
        s32 kind = SelectedKind();
        if (self->nameIs(Name(D_006EC198))) {
            switch (kind) {
            case 2:
                self->model2 = func_0027F8CC(set, Name(D_006EC1A8), Identity(), 0);
                break;
            case 1:
                self->model2 = func_0027F8CC(set, Name(D_006EC328), Identity(), 0);
                break;
            }
            self->fieldB1 = true;
        } else if (self->nameIs(Name(D_006EC338))) {
            switch (kind) {
            case 2:
                self->model2 = func_0027F8CC(set, Name(D_006EC348), Identity(), 0);
                break;
            case 1:
                self->model2 = func_0027F8CC(set, Name(D_006EC368), Identity(), 0);
                break;
            }
            func_00268B34(self->model, Name(D_006EC358));
            self->fieldB1 = true;
        }
        if (func_00266EB8() != Name(D_006EC1B8))
            self->fieldA5 = true;
    }

    if (self->nameIs(Name(D_006EC188))) {
        Name motion = D_006EC020;
        func_0023F6C4(func_0023F4A0(), motion, self->model);
        self->fieldA4 = true;
        self->fieldAC = true;
    } else if (self->nameIs(Name(D_006EC110))) {
        self->fieldA4 = true;
        self->fieldAE = true;
        Name motion = D_006EC040;
        func_0023F6C4(func_0023F4A0(), motion, self->model);
    } else if (self->nameIs(Name(D_006EC1C0))) {
        self->model->field32 = false;
        func_00268B34(self->model, Name(D_006EC1D0));
        func_00268B34(self->model, Name(D_006EC1E0));
        Name motion = D_006EC060;
        func_0023F6C4(func_0023F4A0(), motion, self->model);
        self->fieldA4 = true;
        self->fieldAD = true;
        if (func_00266FA4()) {
            func_002812E0(set, 2);
            func_00281440(set, func_0035A17C(D_006EC1F0), PackVector(0.0f, 925.0f, 8150.0f, 0.0f));
        }
    } else if (self->nameIs(Name(D_006EC130))) {
        func_00268B34(self->model, Name(D_006EC1F8));
        self->fieldB0 = true;
    } else if (self->nameIs(Name(D_006EC208))) {
        func_0026B3FC(self->model, Name(D_006EC218), 0);
        func_0026B3FC(self->model, Name(D_006EC228), 0);
        func_0026B3FC(self->model, Name(D_006EC238), 0);
        func_0026B3FC(self->model, Name(D_006EC248), 0);
        Name motion = D_006EC080;
        func_0023F6C4(func_0023F4A0(), motion, self->model);
        self->fieldA4 = true;
        self->fieldAF = true;
    } else if (self->nameIs(Name(D_006EC258))) {
        func_002801EC(set, self->model);
        self->model = func_0027F8CC(set, Name(D_006EC270), Identity(), 0);
        func_00268B34(self->model, name);
        func_0026B3FC(self->model, Name(D_006EC288), 0);
    } else if (self->nameIs(Name(D_006EC2A0))) {
        s32 table = func_002716BC();
        s32 flags = func_003713F8(table, Name(D_006EC2C0));
        if (flags & 2) {
            func_00268B34(self->model, Name(D_006EC2E0));
        } else {
            func_00268B34(self->model, Name(D_006EC2D0));
            func_00268B34(self->model, Name(D_006EC310));
            func_0026B4A0(self->model);
        }
        func_00268B34(self->model, Name(D_006EC2F0));
        func_00268B34(self->model, Name(D_006EC300));
        {
            Name from, to;
            (NameQuads &)from = (const NameQuads &)D_006EC0A0;
            (NameQuads &)to = (const NameQuads &)D_006EC0C0;
            func_0026AFD8(self->model, to, from);
        }
        Name motion = D_006EC0E0;
        func_0023F6C4(func_0023F4A0(), motion, self->model);
        self->model->field32 = false;
        self->fieldA4 = true;
        self->fieldA6 = true;
        self->fieldB3 = true;
    } else if (self->nameIs(Name(D_006EC2B0))) {
        self->fieldB2 = true;
    }
    func_0023C1D8(self->model->fieldFC, self->field54);
}
