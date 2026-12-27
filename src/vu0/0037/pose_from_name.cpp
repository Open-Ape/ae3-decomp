// EntityTransform_constructFromName_base / EntityTransform_constructFromName: the two copies of the constructor Pose(Name name, s32 mode). A name that is empty or
// equal to D_00719220 gives the identity pose; one equal to D_00719200 gives the unit rotation in all three vectors;
// any other name takes position, rotation and scale from the record PlaceholderTable_find finds (modes 0 and 1 only).
// EntityTransform_construct_base is the default constructor of the same class; EntityTransform_makeMatrix builds the matrix from the vectors.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: VU constant register */
register v4sf vz asm("vf0");

/* The four word lanes of a and b are equal. */
static inline bool Eq128(v4si a, v4si b)
{
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)__builtin_mips5900_pceqw(a, b));
    /* matching device: keep the inverted mask in t7 so that the zero test stays separate from the branch. */
    register u64 difference asm("t7");
    /* matching device: invert the packed comparison results together. */
    __asm__("nor %0,$0,%1" : "=r"(difference) : "r"(p));
    register u64 wide asm("t7") = difference == 0;
    register s32 r asm("t7");
    return r;
}

struct ConstName;

struct Name {
    v4si a, b;
    Name() {}
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
    bool operator==(const ConstName &o) const;
    bool empty() const { return Eq128(a, (v4si)(__int128_t)0) && Eq128(b, (v4si)(__int128_t)0); }
};

/* matching device: constant members give the local copy its own stack slot. */
struct ConstName {
    const v4si a, b;
    ConstName(const Name &o) : a(o.a), b(o.b) {}
};
inline bool Name::operator==(const ConstName &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }

struct Matrix {
    u128 x, y, z, w;
};

struct Pose {
    v4si pos, rotation, scale;
    Matrix transform;
};

/* A placement record: only the three vectors are used here. */
struct Record {
    u8 pad[0x20];
    v4si pos, rotation, scale;
};

extern "C" {
extern const char D_00719220[];
extern const Name D_00719200;
extern void *stagePlaceholders;
Name Octaword_fromText(const char *) throw();
void Matrix_construct(void *);
const Record *PlaceholderTable_find(void *, const Name &);
const Matrix *EntityTransform_makeMatrix(Pose *);
}

static inline u128 Prot3w(u128 a) { return (u128)__builtin_mips5900_prot3w((v4si)a); }
static inline u128 Pcpyud(u128 a, u128 b) { return (u128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }

static inline Matrix Identity()
{
    Matrix m;
    Matrix_construct(&m);
    u128 zero = 0;
    m.w = Pcpyud(zero, Prot3w((u128)vz));
    m.y = Pcpyud(m.w, zero);
    m.x = Prot3w(m.y);
    m.z = Prot3w(m.x);
    return Matrix(m);
}

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack two pairs of float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline bool IsNone(const Name &name)
{
    return name == Octaword_fromText(D_00719220) || name.empty();
}

static inline bool IsUnit(const Name &name)
{
    ConstName unit(D_00719200);
    return name == unit || name.empty();
}

static inline void SetIdentity(Pose *self)
{
    self->pos = MakeVec4(0, 0, 0, 1);
    self->rotation = MakeVec4(0, 0, 0, 1);
    self->scale = MakeVec4(1, 1, 1, 1);
    self->transform = Identity();
}

static inline void SetUnit(Pose *self)
{
    self->pos = MakeVec4(0, 0, 0, 1);
    self->rotation = MakeVec4(0, 0, 0, 1);
    self->scale = MakeVec4(0, 0, 0, 1);
    self->transform = *EntityTransform_makeMatrix(self);
}

static inline void SetFromRecord(Pose *self, const Record *r)
{
    /* matching device: load both rows before the first store. */
    v4si pos = r->pos;
    v4si rotation = r->rotation;
    self->pos = pos;
    self->rotation = rotation;
    self->scale = r->scale;
}

/* Copy of the constructor for derived classes: takes position, rotation and scale from a named place of the stage. */
extern "C" void EntityTransform_constructFromName_base(Pose *self, Name name, s32 mode)
{
    Matrix_construct(&self->transform);
    if (IsNone(name)) {
        SetIdentity(self);
    } else if (IsUnit(name)) {
        SetUnit(self);
    } else {
        /* matching device: two separate tests; `||` becomes one range test. */
        if (mode == 0 ? 1 : mode == 1) {
            SetFromRecord(self, PlaceholderTable_find(stagePlaceholders, name));
        }
        EntityTransform_makeMatrix(self);
    }
}

/* Takes position, rotation and scale from a named place of the stage; the name 'orgin' stands for the origin and
 * 'none' for a scale of zero. */
extern "C" void EntityTransform_constructFromName(Pose *self, Name name, s32 mode)
{
    Matrix_construct(&self->transform);
    if (IsNone(name)) {
        SetIdentity(self);
    } else if (IsUnit(name)) {
        SetUnit(self);
    } else {
        /* matching device: two separate tests; `||` becomes one range test. */
        if (mode == 0 ? 1 : mode == 1) {
            SetFromRecord(self, PlaceholderTable_find(stagePlaceholders, name));
        }
        EntityTransform_makeMatrix(self);
    }
}
