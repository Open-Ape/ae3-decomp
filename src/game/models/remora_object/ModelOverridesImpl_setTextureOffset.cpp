/*
 * ModelOverridesImpl_setTextureOffset and ModelOverridesImpl_setTextureRotation: how the texture in one layer of a material is
 * moved or turned. A second call for the same layer replaces the first.
 *
 * The functions are in a file of their own because they do not match in remora_object.cpp yet. The classes: include/game/models/remora_object.h.
 */
#include "common.h"
#include "m2c_ee_packed.h"

// Per-name lookup tables of one object. Each table is created on first use and searched by its 32-byte name.
// Field and type names are guesses.

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));
typedef unsigned int size_t;
void *operator new(size_t);

static inline s32 Equal(s128 a, s128 b)
{
    u64 differs = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: test the inverted comparison for zero without a bool conversion */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(differs));
    return result;
}

struct Name {
    s128 lo, hi;
    bool operator==(const Name &o) const { return Equal(lo, o.lo) && Equal(hi, o.hi); }
};

/* matching device: the game's one-instruction read of the low lane */
static inline f32 GetX(Vec v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 GetY(Vec v) { return GetX((Vec)__builtin_mips5900_prot3w((Words)v)); }
static inline f32 GetZ(Vec v) { return GetX((Vec)__builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0)); }

struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct LayerChange {
    Name material;
    s32 layer;
    s32 target;                 /* the layer in the shared data; 0 while nothing is changed */
    s32 original;
    Vec4 value;
};

// The library's default allocator argument; its copy constructor gives it a stack slot.
struct Allocator {
    Allocator() {}
    Allocator(const Allocator &) {}
};
template <class T>
struct Vector {
    T *start, *finish, *limit;
    explicit Vector(const Allocator & = Allocator()) : start(0), finish(0), limit(0) {}
    size_t size() const { return size_t(finish - start); }
    T &operator[](size_t i) { return start[i]; }
};

struct ModelOverridesImpl {
    u8 unknown_00[0x44];
    Vector<LayerChange> *offsets;
    Vector<LayerChange> *rotations;
};

extern "C" {
void TextureOffsetVector_pushBack(Vector<LayerChange> *, const LayerChange &);          // push_back
void TextureRotationVector_pushBack(Vector<LayerChange> *, const LayerChange &);          // push_back

// Sets the two-component value of a name and layer.
void ModelOverridesImpl_setTextureOffset(ModelOverridesImpl *self, const Name &material, s32 layer, Vec value)
{
    if (!self->offsets) self->offsets = new Vector<LayerChange>;
    LayerChange change;
    change.material = material;
    change.layer = layer;
    change.target = 0;
    change.original = 0;
    change.value.x = GetX(value);
    change.value.y = GetY(value);
    change.value.z = 0;
    change.value.w = 0;
    for (size_t i = 0;; i++) {
        if (i >= self->offsets->size()) {
        store:  // matching device: the search below jumps back to here
            if (i == self->offsets->size())
                TextureOffsetVector_pushBack(self->offsets, change);
            else
                (*self->offsets)[i] = change;
            return;
        }
        if ((*self->offsets)[i].material == material && (*self->offsets)[i].layer == layer) goto store;
    }
}

// Sets the three-component value of a name and layer.
void ModelOverridesImpl_setTextureRotation(ModelOverridesImpl *self, const Name &material, s32 layer, Vec value)
{
    if (!self->rotations) self->rotations = new Vector<LayerChange>;
    LayerChange change;
    change.material = material;
    change.layer = layer;
    change.target = 0;
    change.original = 0;
    change.value.x = GetX(value);
    change.value.y = GetY(value);
    change.value.z = GetZ(value);
    change.value.w = 0;
    for (size_t i = 0;; i++) {
        if (i >= self->rotations->size()) {
        store:  // matching device: the search below jumps back to here
            if (i == self->rotations->size())
                TextureRotationVector_pushBack(self->rotations, change);
            else
                (*self->rotations)[i] = change;
            return;
        }
        if ((*self->rotations)[i].material == material && (*self->rotations)[i].layer == layer) goto store;
    }
}

}
