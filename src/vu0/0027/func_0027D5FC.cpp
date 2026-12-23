/* matching device: -mvu0-use-vf1-vf31 enables vector scaling and the vf0 constant. */
/* Loads a tree of records (tag "LTB"): each record of type 0 to 3 adds an element to the owner, and its child records of
 * type 10 and 11 add entries that refer to it. Names are inferred from the record strides and the insertion calls. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* matching device: four vector types with equal contents. The compiler treats copies of different struct types as
 * independent, and a copy and a plain quadword as dependent, so the types decide which loads may pass which stores. */
struct RecordVec { u128 q; };
struct VecA { u128 q; };
struct VecB { u128 q; };

static inline u128 load(const RecordVec &from) { RecordVec v = from; return v.q; }
static inline u128 loadA(const RecordVec &from) { VecA v = *(const VecA *)&from; return v.q; }
static inline u128 loadB(const RecordVec &from) { VecB v = *(const VecB *)&from; return v.q; }
static inline void store(VecA &to, u128 q) { VecA v; v.q = q; to = v; }
static inline void store(VecB &to, u128 q) { VecB v; v.q = q; to = v; }

struct Vec4;

/* One component of a vector, read and written through functions. */
struct ElemRef {
    Vec4 *const vec;
    const s32 index;
    ElemRef(Vec4 *v, s32 i) : vec(v), index(i) {}
    f32 get() const;
    operator f32() const;
    void operator=(f32 value) const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

struct Header { u32 tag; s32 unused[2], count; };
struct Record {
    s32 type, unused, children, size; /* size in quadwords */
    RecordVec a, b, c, d, e;
};
struct Owner { u8 pad[0x28]; void *shared; };

extern "C" u8 Scene_Ambient_vtable[], Scene_DirLight_vtable[], Scene_PointLight_vtable[], Scene_HemiSphLight_vtable[], D_006A4508[];

static inline u128 scale(u128 v, f32 factor)
{
    return (u128)__builtin_mips5900_vmulf(15, (Vec)v, factor, (Vec)v);
}

/* The four elements share one layout: table, three vectors, an active flag, a mask and up to two more vectors.
 * matching device: the table (and one mask) is a union with a character, so that its store waits for every load.
 * always_inline keeps the constructors inline after the vector copies are spelled out. */
union Table {
    void *functions;
    char any;
};

struct Element0 {
    Table table;
    Vec4 a, b, c;
    u8 active;
    s32 mask;
    Element0(const Record *r) __attribute__((always_inline));
    ~Element0() { table.functions = D_006A4508; }
};
inline Element0::Element0(const Record *r)
{
    u128 av = load(r->a);
    u128 cv = load(r->c);
    a.q = av;
    c.q = cv;
    active = 0;
    mask = 15;
    b.q = load(r->b);
    table.functions = Scene_Ambient_vtable;
}

struct Element1 {
    Table table;
    VecA a;
    VecB b, c;
    u8 active;
    s32 mask;
    VecB d;
    Element1(const Record *r) __attribute__((always_inline));
    ~Element1() { table.functions = D_006A4508; }
};
inline Element1::Element1(const Record *r)
{
    u128 av = load(r->a);
    u128 dv = scale(load(r->d), -1.0f);
    store(a, av);
    u128 cv = loadB(r->c);
    u128 bv = loadA(r->b);
    store(c, cv);
    store(b, bv);
    active = 0;
    mask = 15;
    store(d, dv);
    table.functions = Scene_DirLight_vtable;
}

struct Element2 {
    Table table;
    Vec4 a, b, c;
    u8 active;
    union {
        s32 mask;
        char any;
    };
    Vec4 d;
    Element2(const Record *r, u128 dv) __attribute__((always_inline));
    ~Element2() { table.functions = D_006A4508; }
};
inline Element2::Element2(const Record *r, u128 dv)
{
    a.q = load(r->a);
    active = 0;
    u128 cv = load(r->c);
    u128 bv = load(r->b);
    c.q = cv;
    b.q = bv;
    d.q = dv;
    mask = 15;
    table.functions = Scene_PointLight_vtable;
}

struct Element3 {
    Table table;
    VecA a, b, c;
    bool active;
    s32 mask;
    Vec4 d;
    VecA e;
    Element3(const Record *r, u128 dv) __attribute__((always_inline));
    ~Element3() { table.functions = D_006A4508; }
};
inline Element3::Element3(const Record *r, u128 dv)
{
    u128 cv = load(r->c);
    u128 av = load(r->a);
    store(c, cv);
    store(a, av);
    active = false;
    d.q = dv;
    mask = 15;
    u128 bv = load(r->b);
    u128 ev = load(r->d);
    store(e, ev);
    store(b, bv);
    table.functions = Scene_HemiSphLight_vtable;
}

struct Entry {
    Vec4 x, y, z, w, scale, unused0, unused1;
    s32 index, id;
};

extern "C" {
s32 func_0027D2FC(Owner *, const Element0 &) throw();
s32 func_0027D194(Owner *, const Element1 &) throw();
s32 func_0027D248(Owner *, const Element2 &) throw();
s32 func_0027D3C4(Owner *, const Element3 &) throw();
void func_002810C4(Owner *);
void func_00441F40(Entry *);
void func_00359E74(Entry *, u128);
void func_0027B50C(void *, const Entry &);
f32 func_0044BD5C(u128, s32) throw();
u128 func_0044BD80(u128, s32, f32) throw();
}

inline f32 ElemRef::get() const
{
    /* matching device: shift the selected EE word to the scalar lane. */
    u128 t;
    f32 value;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vec->q));
    /* matching device: extract the scalar word after the lane shift. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(t));
    return value;
}
inline ElemRef::operator f32() const { return func_0044BD5C(vec->q, index); }
inline void ElemRef::operator=(f32 value) const
{
    VecA *to = (VecA *)vec;
    store(*to, func_0044BD80(vec->q, index, value));
}

static inline Record *next(Record *r)
{
    return (Record *)((u8 *)r + r->size * 16);
}

extern "C" s32 func_0027D5FC(Owner *self, Header *header)
{
    if ((header->tag & 0xFFFFFF) != 0x42544C)
        return -1;
    Record *r = (Record *)(header + 1);
    s32 count = header->count;
    s32 id = -1;
    for (s32 n = 0; n < count; ++n) {
        switch (r->type) {
        case 0:
            id = func_0027D2FC(self, Element0(r));
            break;
        case 1:
            id = func_0027D194(self, Element1(r));
            break;
        case 2: {
            Vec4 radii = Vec4(r->d.q);
            radii[3] = __builtin_sqrtf(radii[3].get());
            id = func_0027D248(self, Element2(r, radii.q));
            break;
        }
        case 3:
            id = func_0027D3C4(self, Element3(r, scale(r->e.q, -1.0f)));
            break;
        }
        s32 children = r->children;
        r = next(r);
        for (s32 i = 0; i < children; ++i, r = next(r)) {
            switch (r->type) {
            case 10: {
                Entry entry;
                func_00441F40(&entry);
                entry.index = -1;
                entry.id = id;
                func_00359E74(&entry, r->a.q);
                entry.w.q = r->b.q;
                entry.scale = Vec4(scale(r->c.q, 0.5f));
                entry.index = 0;
                func_0027B50C(self->shared, entry);
                break;
            }
            case 11: {
                Entry entry;
                Vec4 &point = *(Vec4 *)&r->a;
                func_00441F40(&entry);
                entry.index = -1;
                entry.id = id;
                entry.w.q = m2c_ee_pcpyud(0, m2c_ee_prot3w((u128)unit));
                entry.y.q = m2c_ee_pcpyud(entry.w.q, 0);
                entry.x.q = m2c_ee_prot3w(entry.y.q);
                entry.z.q = m2c_ee_prot3w(entry.x.q);
                /* matching device: replace W with 1 while preserving XYZ. */
                entry.w.q = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, point.q)), point.q);
                entry.scale[0] = (f32)point[3];
                entry.index = 1;
                func_0027B50C(self->shared, entry);
                break;
            }
            }
        }
    }
    func_002810C4(self);
    return count;
}
