// VBindingState_construct: constructor of the state that binds a rope to one of its nodes ("VBindingState").
// Measures the distance from the node to the anchor, places the free end that far along the rope and moves the model
// there. Field names are inferred from their use.
/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU zero and one lanes from vf0. */
register v4sf vz asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct Block { u128 rows[4]; };
struct Node { u8 pad[0x2C]; void *transform; };
typedef void (*Method)(void *, int);
struct Chain {
    u8 pad[0x180];
    u128 start;
    u8 pad190[0x60];
    u128 end;
    u8 pad200[0x60];
    Node **begin, **finish;
    u8 pad268[0x1C];
    Method *track;
    u8 gap[0x18];
    Block mat;

    u32 size() const { return finish - begin; }
    Node *&at(u32 i);
};
struct Self {
    const void *table;
    u8 pad4[0x10];
    Chain *owner;
    u8 pad18[0x28];
    u32 index;
    u8 pad44[0xC];
    u128 target, anchor;
    f32 length;
    bool f74;
    s32 f78;
    f32 f7C;
    bool f80;
    f32 timer, step;
    s32 elapsed;
    bool started, ridden;
};

extern "C" {
extern const char D_0071C2D0[]; /* VBindingState */
extern const char D_0071C218[]; /* vector */
extern const char VBindingState_vtable[];
void _ZSt20__throw_out_of_rangePKc(const char *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(Self *, const Name &);
void Timer_set(f32 *, f32);
void RopeEntity_makeLineMatrix(Block *, void *);
void Matrix_construct(Matrix *);
Block *Matrix_invert(Block *, const Block *);
u128 multiplyMatrixVector(Block *, u128);
/* matching device: takes the vector as u128; the definition uses a float vector. */
f32 simd_getZ(u128);
bool rope_isPlayerHipDropping();
}

inline Node *&Chain::at(u32 i)
{
    if (i >= size())
        _ZSt20__throw_out_of_rangePKc(D_0071C218);
    return begin[i];
}

struct Timer {
    f32 value;
    Timer(f32 v) { Timer_set(&value, v); }
};

static inline u128 point(u128 v)
{
    /* matching device: pack a constant homogeneous lane without conversion. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
}

static inline v4sf normalize(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Block Inverse(const Block &m)
{
    Block t;
    Matrix_construct((Matrix *)&t);
    return *Matrix_invert(&t, &m);
}

static inline Block LocalFrame(const Node *node)
{
    Block world;
    RopeEntity_makeLineMatrix(&world, node->transform);
    return Inverse(world);
}

static inline Matrix Translate(u128 t)
{
    Matrix m;
    Matrix_construct(&m);
    v4sf w;
    /* matching device: reserve a VU destination overwritten by the two masked moves. */
    __asm__ volatile("" : "=j"(w));
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.y = (v4si)r1;
    m.x = r0;
    m.z = r2;
    return Matrix(m);
}

extern "C" void VBindingState_construct(Self *self, u32 index, u128 position, Chain *owner)
{
    {
        Name name;
        Octaword_fromText(&name, D_0071C2D0);
        EntityState_construct_base(self, name);
    }
    self->table = VBindingState_vtable;
    self->f74 = false;
    self->f78 = 0;
    self->f7C = 0.0f;
    self->f80 = false;
    Timer_set(&self->timer, 0.0f);
    self->length = 0.0f;
    self->step = 0.1f;
    self->started = false;
    self->owner = owner;
    self->index = index;
    self->anchor = self->target = position;

    Node *node = owner->at(index);
    u128 anchor = self->anchor;
    Block local = LocalFrame(node);
    f32 length = simd_getZ(multiplyMatrixVector(&local, point(anchor)));
    self->length = length;
    Chain *chain = self->owner;
    v4sf offset = normalize((v4sf)__builtin_mips5900_vsub(15, (v4sf)chain->end, (v4sf)chain->start, (v4sf)chain->end));
    offset = __builtin_mips5900_vmulf(15, offset, length, offset);
    self->target = (u128)__builtin_mips5900_vadd(15, (v4sf)chain->start, offset, (v4sf)chain->start);
    chain->track[0](&chain->track, 1);

    Chain *target = self->owner;
    Matrix m = Translate(self->target);
    target->mat.rows[0] = (u128)m.x;
    target->mat.rows[1] = (u128)m.y;
    target->mat.rows[2] = (u128)m.z;
    target->mat.rows[3] = (u128)m.w;
    self->timer = Timer(0.2f).value;
    self->elapsed = 0;
    self->ridden = rope_isPlayerHipDropping();
}
