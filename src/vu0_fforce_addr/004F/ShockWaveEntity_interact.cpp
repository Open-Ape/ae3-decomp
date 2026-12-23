#include "game/entity/ShockWaveEntity.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations and vf0 supplies the constant vector.
 * matching device: -fforce-addr folds the array addresses into their loads and stores. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

struct Entry { Entity *item; s32 part; };
struct Hits { Entry *items; s32 count; u8 valid; };
struct NewHit : Hit {
    NewHit(Vec direction, s128 position, f32 power, u128 kind, s64 serial)
    {
        (s128 &)this->direction = (s128)direction;
        (s128 &)this->position = position;
        this->power = power;
        this->kind = kind;
        this->serial = serial;
    }
};

/* std::vector<Entry> in the shape of the GCC 3.2 library. */
struct __false_type {};
struct iterator {
    Entry *_M_current;
    explicit iterator(Entry *const &i) : _M_current(i) {}
    Entry *const &base() const { return _M_current; }
};
inline s32 operator-(const iterator &a, const iterator &b) { return a.base() - b.base(); }

struct EntryVector;
extern "C" {
extern s64 D_006A2F28;
void func_0028552C(Hits *, s128, f32, void *, u8);
/* matching device: the definition takes the item pointer as a 32-bit integer; the register use is the same. */
bool func_004FC124(ShockWaveEntity *, const EntryVector *, Entity *, s32);
iterator func_004FC07C(iterator, iterator, iterator, __false_type);
/* matching device: the empty library tag is an extra argument that the definition does not name. */
void func_004FC048(iterator, iterator, __false_type);
void func_0044BE94(Hits *);
}

struct EntryVector {
    Entry *_M_start, *_M_finish, *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator first, iterator last)
    {
        iterator i(func_004FC07C(last, end(), first, __false_type()));
        func_004FC048(i, end(), __false_type());
        _M_finish = _M_finish - (last - first);
        return first;
    }
    void clear() { erase(begin(), end()); }
};

static inline s64 nextSerial() { return D_006A2F28++; }

/* matching device: (s128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
/* Notifies every hit that is in the entered list and not in the ignored one, then empties both lists. */
extern "C" void ShockWaveEntity_interact(ShockWaveEntity *self)
{
    Hits hits;
    func_0028552C(&hits, (s128)self->location, self->outerRadius, self->source, 4);
    for (s32 i = 0; i < hits.count; ++i) {
        Entity *item = hits.items[i].item;
        s32 part = hits.items[i].part;
        if (func_004FC124(self, (EntryVector *)&self->outer, item, part) && !func_004FC124(self,
                                                                                           (EntryVector *)&self->inner, item, part)) {
            f32 strength = self->power;
            s128 key = (s128 &)self->hitKind;
            NewHit hit(normalize(sub(item->position, self->location)), 0, strength, key, nextSerial());
            item->onHit(self, part, &hit);
        }
    }
    ((EntryVector &)self->inner).clear();
    ((EntryVector &)self->outer).clear();
    func_0044BE94(&hits);
}
