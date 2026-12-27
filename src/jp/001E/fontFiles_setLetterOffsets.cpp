// Fills the spacing table of the main font (what to add on each side of a character); there are numbers for three fonts.
#ifdef VERSION_SCPS_15096
// The later version reads these numbers from a file. Names are inferred from the use.
#include "common.h"

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String;

extern "C" {
s32 memcmp(const void *a, const void *b, u32 n) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();  // string::string(const char *, const allocator &)
s32 string_compare(const char *const *a, const String *b) throw();        // string::compare(const string &) const
void string_Rep_M_destroy(Rep *r, const Alloc *a) throw();                      // string::_Rep::_M_destroy
void string_Rep_M_dispose(Rep *r, const Alloc *a) throw();                      // string::_Rep::_M_dispose
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
}

static inline s32 exchangeAndAdd(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    u32 len, cap;
    s32 ref;
    void dispose(const Alloc *a) { if (exchangeAndAdd(&ref, -1) <= 0) string_Rep_M_destroy(this, a); }
};

struct String {
    char *p;
    u32 size() const { return ((Rep *)p - 1)->len; }
} __attribute__((aligned(16)));

// matching device: the first string of the function has the library calls expanded in place, the others call them.
struct FirstString : String {
    FirstString(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~FirstString()
    {
        Alloc a;
        ((Rep *)p - 1)->dispose(&a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
};
struct NextString : String {
    NextString(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~NextString()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
};

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

typedef char *Name;
static inline u32 length(const Name &s) { return ((Rep *)s - 1)->len; }

static inline bool sameFirst(const Name &a, const String &b)
{
    u32 size = length(a);
    u32 osize = b.size();
    u32 len = min(size, osize);
    s32 r = memcmp(a, b.p, len);
    if (!r) r = size - osize;
    return r == 0;
}
static inline bool same(const Name &a, const String &b) { return string_compare(&a, &b) == 0; }

// What to add on each side of a character.
// matching device: an array, so that the scheduler cannot tell the four numbers apart.
struct Space {
    enum { LEFT, TOP, RIGHT, BOTTOM };
    s32 side[4];
    Space() { reset(); }
    Space(const Space &o)
    {
        side[LEFT] = o.side[LEFT];
        side[TOP] = o.side[TOP];
        side[RIGHT] = o.side[RIGHT];
        side[BOTTOM] = o.side[BOTTOM];
    }
    Space &operator=(const Space &o)
    {
        side[LEFT] = o.side[LEFT];
        side[TOP] = o.side[TOP];
        side[RIGHT] = o.side[RIGHT];
        side[BOTTOM] = o.side[BOTTOM];
        return *this;
    }
    void reset()
    {
        side[BOTTOM] = 0;
        side[RIGHT] = 0;
        side[TOP] = 0;
        side[LEFT] = 0;
    }
};

struct Less {
    bool operator()(const u32 &a, const u32 &b) const { return a < b; }
};
struct Value {
    u32 first;
    Space second;
    Value(const u32 &k, const Space &v) : first(k), second(v) {}
};
struct Node {
    s32 color;
    Node *parent, *left, *right;
    Value value;
};
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
    Value &operator*() const { return node->value; }
};
struct Tree;

extern "C" void LetterOffsetIterator_copy(void *to, const Iter *from) throw();                  // iterator(const iterator &)
// matching device: the copy for the call below goes through the copy constructor out of line.
struct IterArgument {
    Node *node;
    IterArgument(const Iter &o) { LetterOffsetIterator_copy(this, &o); }
    IterArgument(const IterArgument &o);
};

extern "C" {
void LetterWidths_eraseSubtree(Tree *t, Node *n) throw();                                       // _Rb_tree::_M_erase
Iter LetterOffsetMap_lowerBound(Tree *t, const u32 &k) throw();                                  // _Rb_tree::lower_bound
Iter LetterOffsetMap_insertNear(Tree *t, IterArgument pos, const Value &v) throw();              // _Rb_tree::insert_unique
Space &LetterWidths_get(Tree *t, const u32 &k) throw();                                // map::operator[]
}

// matching device: an enum keeps the element count independent of the stores to the numbers above.
enum Count { NONE = 0, MANY = 0x7FFFFFFF };

struct Tree {
    Node *header;
    Count count;
    s32 compare;
    Iter end() { return header; }
    Iter insert(Iter pos, const Value &v) { return LetterOffsetMap_insertNear(this, pos, v); }
    Space &operator[](const u32 &k) { return LetterWidths_get(this, k); }
    // matching device: the first use of map::operator[] is expanded in place.
    Node *place(const u32 &k)
    {
        Iter i = LetterOffsetMap_lowerBound(this, k);
        if (i.node == end().node || Less()(k, (*i).first))
            i = insert(i, Value(k, Space()));
        return i.node;
    }
};

struct FontSpacing {
    Name unk0, name, unk8;
    s32 padC;
    Space all;   // 0x10: for every character
    Tree map;    // 0x20: for single characters
    void reset()
    {
        all.side[Space::BOTTOM] = 0;
        all.side[Space::RIGHT] = 0;
        all.side[Space::TOP] = 0;
        all.side[Space::LEFT] = 0;
        if (map.count != NONE) {
            LetterWidths_eraseSubtree(&map, map.header->parent);
            map.count = NONE;
            map.header->left = map.header;
            map.header->parent = 0;
            map.header->right = map.header;
        }
    }
};

extern "C" {
extern FontSpacing *D_0063F968;
extern char D_006DBD90[];  // "girl_seurat_18x18.apefnt"
extern char D_006DBDB0[];  // "boy_rodin_18x18.apefnt"
}

extern "C" void fontFiles_setLetterOffsets(void)
{
    Space space;

    D_0063F968->reset();
    if (sameFirst(D_0063F968->name, FirstString("mgs_rodin_18x18.apefnt"))) {
        D_0063F968->all.side[Space::BOTTOM] = -24;
        D_0063F968->all.side[Space::TOP] = 0;
        space.reset();
        space.side[Space::TOP] = 16;
        space.side[Space::BOTTOM] = -16;
        Node *node = D_0063F968->map.place(0xFF51);
        node->value.second.side[Space::LEFT] = space.side[Space::LEFT];
        node->value.second.side[Space::TOP] = space.side[Space::TOP];
        node->value.second.side[Space::RIGHT] = space.side[Space::RIGHT];
        node->value.second.side[Space::BOTTOM] = space.side[Space::BOTTOM];
        space.reset();
        space.side[Space::TOP] = 16;
        space.side[Space::BOTTOM] = -16;
        D_0063F968->map[0xFF54] = space;
        space.reset();
        space.side[Space::BOTTOM] = -24;
        D_0063F968->map[0xFF1A] = space;
        space.reset();
        space.side[Space::BOTTOM] = -16;
        D_0063F968->map[0x3067] = space;
        space.reset();
        space.side[Space::TOP] = 32;
        space.side[Space::BOTTOM] = -32;
        D_0063F968->map[0x30D8] = space;
        space.reset();
        space.side[Space::BOTTOM] = -16;
        D_0063F968->map[0x3042] = space;
        space.reset();
        space.side[Space::BOTTOM] = -16;
        D_0063F968->map[0x3046] = space;
    } else if (same(D_0063F968->name, NextString(D_006DBD90))) {
        D_0063F968->all.side[Space::TOP] = 0;
        D_0063F968->all.side[Space::BOTTOM] = 0;
        space.reset();
        space.side[Space::RIGHT] = 32;
        D_0063F968->map[0x3093] = space;
        space.reset();
        space.side[Space::RIGHT] = -48;
        D_0063F968->map[0x30FC] = space;
        space.reset();
        space.side[Space::BOTTOM] = -32;
        D_0063F968->map[0x3005] = space;
        space.reset();
        space.side[Space::BOTTOM] = -48;
        D_0063F968->map[0xFF1A] = space;
        space.reset();
        space.side[Space::LEFT] = 16;
        space.side[Space::RIGHT] = -16;
        D_0063F968->map[0xFF1B] = space;
        space.reset();
        space.side[Space::LEFT] = 32;
        space.side[Space::BOTTOM] = -32;
        D_0063F968->map[0x30CA] = space;
        space.reset();
        space.side[Space::RIGHT] = -32;
        D_0063F968->map[0x30FB] = space;
        space.reset();
        space.side[Space::LEFT] = 16;
        space.side[Space::RIGHT] = -16;
        D_0063F968->map[0x304D] = space;
    } else if (same(D_0063F968->name, NextString(D_006DBDB0))) {
        D_0063F968->all.side[Space::TOP] = 0;
        D_0063F968->all.side[Space::BOTTOM] = 0;
        space.reset();
        space.side[Space::TOP] = 16;
        space.side[Space::BOTTOM] = -16;
        D_0063F968->map[0xFF51] = space;
        space.reset();
        space.side[Space::TOP] = 16;
        space.side[Space::BOTTOM] = -16;
        D_0063F968->map[0xFF54] = space;
        space.reset();
        space.side[Space::BOTTOM] = -32;
        D_0063F968->map[0x3005] = space;
        space.reset();
        space.side[Space::BOTTOM] = -48;
        D_0063F968->map[0xFF1A] = space;
        space.reset();
        space.side[Space::TOP] = 8;
        space.side[Space::BOTTOM] = -8;
        D_0063F968->map[0x3045] = space;
    }
}
#endif
