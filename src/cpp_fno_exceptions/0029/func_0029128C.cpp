// Remember the requested colour name, look it up in the scene's name-to-colour map (a GCC 3.2 std::map) and pass
// the colour to the scene's fader. An unknown name gives the zero vector.
#include "common.h"

struct Name {
    u128 word[2];
    const char *text() const { return (const char *)this; }
};

struct Vec {
    u128 q;
    Vec() {}
};

static inline Vec zero()
{
    Vec v;
    u128 q;
    /* matching device: read the constant zero vector register, in place in the instruction order. */
    __asm__ volatile("qmfc2 %0,$vf0" : "=r"(q));
    v.q = q;
    return v;
}

template <class T> inline const T &min(const T &a, const T &b)
{
    if (b < a)
        return b;
    return a;
}

struct NewAllocator {
    NewAllocator() {}
    ~NewAllocator() {}
};
struct Allocator : NewAllocator {
    Allocator() {}
    Allocator(const Allocator &) {}
    ~Allocator() {}
};

class Text;
struct String;
struct Iter;
struct Position;
struct Last;
struct Node;
struct Pair;
/* matching device: the definitions take plain words and pointers; the real types are used here. */
extern "C" {
int memcmp(const void *, const void *, unsigned int);
void func_00627128(String *, const char *, const Allocator *);
void func_00626FB0(Text *, const Text *);
void func_006271F8(String *);
void func_005241CC(Pair *);
void func_005242E8(Position *, const Iter *);
void func_0052420C(Last *, Node *);
}

// std::string: the length sits in the header in front of the characters. Text is the string without
// its destructor, because the out-of-line pair destructor already releases the key.
class Text {
    struct Rep {
        u32 length, capacity;
        s32 refs;
    };
    const char *data;
    Rep *rep() const { return &((Rep *)data)[-1]; }

public:
    Text() {}
    Text(const Text &o) { func_00626FB0(this, &o); }
    u32 size() const { return rep()->length; }
    int compare(const Text &o) const
    {
        u32 mine = size(), other = o.size();
        int r = memcmp(data, o.data, min(mine, other));
        if (r == 0)
            r = mine - other;
        return r;
    }
};
inline bool operator<(const Text &a, const Text &b) { return a.compare(b) < 0; }

struct String : Text {
    String(const char *s, const Allocator &a = Allocator()) { func_00627128(this, s, &a); }
    ~String() { func_006271F8(this); }
};

struct Less {
    bool operator()(const Text &a, const Text &b) const { return a < b; }
};

struct Pair {
    Text first;
    Vec second;
    Pair(const Text &k, const Vec &v) : first(k), second(v) {}
    ~Pair() { func_005241CC(this); }
};

struct Node {
    s32 color;
    Node *parent, *left, *right;
    Pair value;
};

struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
    bool operator!=(const Iter &o) const { return node != o.node; }
};
struct Position {
    Node *node;
    Position(const Position &o) { node = o.node; }
    Position(const Iter &o) { func_005242E8(this, &o); }
};
struct Last {
    Node *node;
    Last(Node *n) { func_0052420C(this, n); }
    Last(const Last &o) { node = o.node; }
};

/* matching device: assembler names tie the out-of-line members to their addresses. */
struct ColorMap {
    Node *header;
    u32 count;
    Less less;
    Iter find(const Text &k) __asm__("func_00523798");
    Iter lowerBound(const Text &k) __asm__("func_00523850");
    Iter insertUnique(Position at, const Pair &v) __asm__("func_005238D0");
    Iter insert(Iter at, const Pair &v) { return insertUnique(at, v); }
    Iter end() { return Iter(header); }
    Last last() { return Last(header); }
};

struct Fader;
/* matching device: the definition takes the vector as a packed 128-bit value. */
extern "C" void func_0038A5E8(Fader *, Vec, f32);
extern const f32 D_006EF800;

static inline const f32 &held(const f32 &v)
{
    const f32 *p = &v;
    /* matching device: keep the address of the constant in a register. */
    __asm__("" : "+r"(p));
    return *p;
}

struct Scene {
    char pad_0[0x118];
    Fader *fader;
    char pad_11C[0x14];
    ColorMap colors;

    Vec color(Name name)
    {
        const char *text = name.text();
        String key(text);
        const Text &k = key;
        if (colors.find(k) != colors.end()) {
            // std::map::operator[]
            Iter i = colors.lowerBound(k);
            if (i.node == colors.last().node || colors.less(k, i.node->value.first))
                i = colors.insert(i, Pair(k, Vec()));
            return i.node->value.second;
        }
        return zero();
    }
    void fade(Name name)
    {
        if (fader) {
            Vec v = color(name);
            func_0038A5E8(fader, v, held(D_006EF800));
        }
    }
};
extern Scene *D_00691FE0;
extern Name D_0073FD60;

extern "C" void func_0029128C(Name name)
{
    D_0073FD60 = name;
    Scene *scene = D_00691FE0;
    if (scene)
        scene->fade(name);
}
