/* matching device: -mvu0-use-vf1-vf31 enables the VU0 moves in the translation matrix. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix {
    s128 x, y, z;
    Vec w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct Block { s128 rows[4]; };

/* Layouts inferred from the calls and field accesses. Names are guesses. */
struct List;
struct Entry { List *(**table)(Entry *, s128); };
struct Owner {
    u8 pad0[0x30];
    s128 position;
    u8 pad40[0x690];
    Block vectorMap;
    u8 pad710[0x154];
    u8 locks[8];
};
struct State_kite {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x2C];
    s32 frames;
    f32 timer;
    bool locked;
    Name target;
    s128 offset;
};

extern "C" {
extern const s128 D_0071BA30; /* "iVectorMap" */
extern const Name D_0071BA10, D_0071BA40, D_0071BA60, D_0071BA80;
void Matrix_construct(Matrix *);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
f32 fastCos(f32);
f32 fastSin(f32);
s32 MessagePipe_takeName(void *, const Name &, Name *);
Entry *entities_findByName(const Name *);
void VectorMap_set(List *, const Name &, s128);
s128 VectorMap_get(List *, const Name &);
}

static inline Matrix translate(s128 position)
{
    Matrix m;
    Matrix_construct(&m);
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

static inline void put(List *list, const Name &key, s128 value)
{
    Name name = key;
    VectorMap_set(list, name, value);
}

static inline s128 get(List *list, const Name &key)
{
    Name name = key;
    return VectorMap_get(list, name);
}

extern "C" void State_kite_onUpdate(State_kite *self)
{
    ++self->frames;
    Timer_advance(&self->timer, 1.0f);
    if (!self->locked) {
        Name name = D_0071BA10;
        if (MessagePipe_takeName(self->owner->locks, name, &self->target))
            self->locked = true;
        return;
    }
    Entry *entry = entities_findByName(&self->target);
    if (entry) {
        List *list = entry->table[2](entry, D_0071BA30);
        if (list) {
            put(list, D_0071BA40, self->owner->position);
            put(list, D_0071BA80, get(list, D_0071BA60));
        }
    }
    f32 x = fastCos(Timer_get(&self->timer)) * 50.0f;
    f32 y = fastSin(Timer_get(&self->timer)) * 40.0f;
    s128 offset = m2c_ee_vec4_bits(x, y, 0.0f, 0.0f);
    self->offset = offset;
    Owner *owner = self->owner;
    Matrix m = translate(offset);
    owner->vectorMap.rows[0] = m.x;
    owner->vectorMap.rows[1] = m.y;
    owner->vectorMap.rows[2] = m.z;
    owner->vectorMap.rows[3] = (s128)m.w;
}
