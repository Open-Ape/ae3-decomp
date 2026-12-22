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
struct Setting {
    Name name;
    s32 id, unk24, unk28;
    Vec4 value;
};
struct Mark {
    Name name;
    s32 count;
};
struct Link {
    Name name;
    s32 target, slot;
};

// The library's default allocator argument; its copy constructor gives it a stack slot.
struct Allocator {
    Allocator() {}
    Allocator(const Allocator &) {}
};
template <class T>
class Iterator {
    T *current;
public:
    Iterator() : current(0) {}
    explicit Iterator(T *const &p) : current(p) {}
    T *const &base() const { return current; }
    T *operator->() const { return current; }
    Iterator &operator++() { ++current; return *this; }
    bool operator!=(const Iterator &o) const { return current != o.current; }
};
template <class T>
struct Vector {
    T *start, *finish, *limit;
    explicit Vector(const Allocator & = Allocator()) : start(0), finish(0), limit(0) {}
    size_t size() const { return size_t(finish - start); }
    T &operator[](size_t i) { return start[i]; }
    Iterator<T> begin() { return Iterator<T>(start); }
    Iterator<T> end() { return Iterator<T>(finish); }
};

struct NameTables {
    u8 unk0[0x44];
    Vector<Setting> *pairs;
    Vector<Setting> *triples;
    Vector<Mark> *marks;
    Vector<Link> *links;
};

extern "C" {
void func_00514E60(Vector<Setting> *, const Setting &);          // push_back
void func_00514EE0(Vector<Setting> *, const Setting &);          // push_back
Iterator<Mark> func_00514F60(Vector<Mark> *, Iterator<Mark>);                    // erase
void func_00514FBC(Vector<Mark> *, const Mark &);                // push_back
void func_00515024(Vector<Link> *, const Link &);                // push_back

// Sets the two-component value of a name and id.
void func_005146E0(NameTables *self, const Name &name, s32 id, Vec value)
{
    if (!self->pairs) self->pairs = new Vector<Setting>;
    Setting setting;
    setting.name = name;
    setting.id = id;
    setting.unk24 = 0;
    setting.unk28 = 0;
    setting.value.x = GetX(value);
    setting.value.y = GetY(value);
    setting.value.z = 0;
    setting.value.w = 0;
    for (size_t i = 0;; i++) {
        if (i >= self->pairs->size()) {
        store:  // the search below jumps back here, which keeps the retail block order
            if (i == self->pairs->size())
                func_00514E60(self->pairs, setting);
            else
                (*self->pairs)[i] = setting;
            return;
        }
        if ((*self->pairs)[i].name == name && (*self->pairs)[i].id == id) goto store;
    }
}

// Sets the three-component value of a name and id.
void func_0051484C(NameTables *self, const Name &name, s32 id, Vec value)
{
    if (!self->triples) self->triples = new Vector<Setting>;
    Setting setting;
    setting.name = name;
    setting.id = id;
    setting.unk24 = 0;
    setting.unk28 = 0;
    setting.value.x = GetX(value);
    setting.value.y = GetY(value);
    setting.value.z = GetZ(value);
    setting.value.w = 0;
    for (size_t i = 0;; i++) {
        if (i >= self->triples->size()) {
        store:  // the search below jumps back here, which keeps the retail block order
            if (i == self->triples->size())
                func_00514EE0(self->triples, setting);
            else
                (*self->triples)[i] = setting;
            return;
        }
        if ((*self->triples)[i].name == name && (*self->triples)[i].id == id) goto store;
    }
}

// Adds a mark for a name unless it has one, or removes every mark of that name.
void func_005149C0(NameTables *self, const Name &name, u8 remove)
{
    if (!self->marks) self->marks = new Vector<Mark>;
    if (remove) {
        Iterator<Mark> it = self->marks->begin();
        while (it != self->marks->end()) {
            if (it->name == name)
                it = func_00514F60(self->marks, it);
            else
                ++it;
        }
    } else {
        Iterator<Mark> it;
        for (it = self->marks->begin(); it != self->marks->end(); ++it)
            if (it->name == name) return;
        Mark mark;
        mark.name = name;
        mark.count = 0;
        func_00514FBC(self->marks, mark);
    }
}

// Links a name to a target.
void func_00514B28(NameTables *self, const Name &name, s32 target)
{
    if (!self->links) self->links = new Vector<Link>;
    for (size_t i = 0;; i++) {
        if (i >= self->links->size()) {
        store:  // the search below jumps back here, which keeps the retail block order
            Link link;
            link.name = name;
            link.target = target;
            link.slot = -1;
            if (i == self->links->size())
                func_00515024(self->links, link);
            else
                (*self->links)[i] = link;
            return;
        }
        if ((*self->links)[i].name == name) goto store;
    }
}
}
