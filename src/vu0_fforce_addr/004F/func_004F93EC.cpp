#include "common.h"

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

/* Layout and field names inferred from the query, the two hit lists and the message copies. */
struct Scene;
struct Item;
struct Entry { Item *item; s32 part; };
struct Hits { Entry *items; s32 count; u8 valid; };
struct Message {
    s128 direction, position;
    f32 strength;
    s128 key;
    s64 serial;
    Message(Vec direction, s128 position, f32 strength, s128 key, s64 serial)
        : direction((s128)direction), position(position), strength(strength), key(key), serial(serial) {}
};
struct Methods {
    u8 pad[0x18];
    s32 (*notify)(Item *, Scene *, s32, const Message *);
};
struct Item {
    Methods *vt;
    u8 pad04[0x2C];
    Vec position;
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
/* matching device: the radius is declared before the skipped object, which keeps the argument registers and
   gives the retail load order; the definition has it last. */
void func_0028552C(Hits *, s128, f32, void *, u8);
/* matching device: the definition takes the item pointer as a 32-bit integer; the register use is the same. */
bool func_004FC124(Scene *, const EntryVector *, Item *, s32);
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
struct Scene {
    u8 pad00[0x74];
    f32 radius;
    u8 pad78[4];
    f32 strength;
    u8 pad80[0x10];
    Vec position;
    void *owner;
    u8 padA4[0xC];
    s128 key;
    u8 padC0[0x30];
    EntryVector ignored, entered;
};

static inline s64 nextSerial() { return D_006A2F28++; }

/* Notifies every hit that is in the entered list and not in the ignored one, then empties both lists. */
extern "C" void func_004F93EC(Scene *self)
{
    Hits hits;
    func_0028552C(&hits, (s128)self->position, self->radius, self->owner, 4);
    for (s32 i = 0; i < hits.count; ++i) {
        Item *item = hits.items[i].item;
        s32 part = hits.items[i].part;
        if (func_004FC124(self, &self->entered, item, part) && !func_004FC124(self, &self->ignored, item, part)) {
            f32 strength = self->strength;
            s128 key = self->key;
            Message message(normalize(sub(item->position, self->position)), 0, strength, key, nextSerial());
            item->vt->notify(item, self, part, &message);
        }
    }
    self->ignored.clear();
    self->entered.clear();
    func_0044BE94(&hits);
}
