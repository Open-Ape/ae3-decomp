// Owner constructor: builds the Mgr (vector<Item*>, map<String, Item*>, deque) and registers five items.
// Registration 1 has map::operator[] and vector::push_back inlined; registrations 2-5 call them out of line.
// The end() iterator is built by an out-of-line call (tree_makeIterator_RemoteCommand) that takes the header node as an argument;
// written that way, `move a0,<end slot>` directly follows the find call and the scheduler keeps it with the call,
// which gives registrations 3 and 4 their `move a1` before `move a0` order.
#include "common.h"
typedef unsigned int size_t;

extern "C" {
void *operator_new(size_t) throw();
void *malloc(size_t) throw();
void *malloc_alloc_oom_malloc(size_t) throw();
int memcmp(const void *, const void *, size_t) throw();
extern s32 game_consoleLink;
extern char RemoteCommand_Reset_vtable[];
extern char RemoteCommand_List_vtable[];
extern char RemoteCommand_Help_vtable[];
extern char RemoteCommand_UnknownCommand_vtable[];
extern char RemoteCommand_TexDb_vtable[];
extern char RemoteConnection_vtable[];
extern char CDeci2Connect_vtable[];
extern char RemoteConnection_Null_vtable[];
extern char D_007138C0[];
extern char D_007138C8[];
extern char D_007138D0[];
extern char D_007138D8[];
extern char D_007138E0[];
}

inline void *operator new(size_t, void *p) throw() { return p; }

template <class T>
inline const T &min(const T &a, const T &b)
{
    if (b < a)
        return b;
    return a;
}

struct VAlloc { VAlloc() throw() {} VAlloc(const VAlloc &) throw() {} };
struct MAlloc { MAlloc() throw() {} MAlloc(const MAlloc &) throw() {} };
struct CAlloc { CAlloc() throw() {} CAlloc(const CAlloc &) throw() {} };
struct Alloc { Alloc() throw() {} ~Alloc() throw(); } __attribute__((aligned(16)));
extern "C" void _ZNSaISsED1Ev(Alloc *) throw();
inline Alloc::~Alloc() throw() { _ZNSaISsED1Ev(this); }

static inline int traits_compare(const char *__s1, const char *__s2, size_t __n)
{
    return memcmp(__s1, __s2, __n);
}

struct StrBase {
    char *p;
    struct Rep { size_t len; size_t cap; int ref; };
    Rep *rep() const { return &((Rep *)p)[-1]; }
    size_t size() const { return rep()->len; }
    const char *data() const { return p; }
    int compare(const StrBase &o) const {
        const size_t __size = size();
        const size_t __osize = o.size();
        const size_t __len = min(__size, __osize);
        int __r = traits_compare(data(), o.data(), __len);
        if (!__r) __r = __size - __osize;
        return __r;
    }
};
extern "C" void string_constructWithCString(StrBase *, const char *, const CAlloc *) throw();
extern "C" void string_destruct(StrBase *) throw();
extern "C" void string_constructCopy(StrBase *, const StrBase *) throw();
struct String : StrBase {
    String(const char *s, const CAlloc &a = CAlloc()) throw();
    String(const String &o) throw();
    ~String() throw();
};
inline String::String(const char *s, const CAlloc &a) throw() { string_constructWithCString(this, s, &a); }
inline String::String(const String &o) throw() { string_constructCopy(this, &o); }
inline String::~String() throw() { string_destruct(this); }
struct KStr : StrBase {
    KStr(const StrBase &o) { string_constructCopy(this, &o); }
};

struct Item {
    void *vt;
    StrBase s4;
    void *v[3];
    StrBase m_name;
    StrBase s18;
    const String &name() const { return (const String &)m_name; }
    Item(const String &s) throw();
    static void *operator new(size_t n) { return operator_new(n); }
};
extern "C" void RemoteCommand_construct_base(Item *, const String &) throw();
inline Item::Item(const String &s) throw() { RemoteCommand_construct_base(this, s); }
struct ItemD : Item {
    ItemD(const char *n, void *vtbl) throw() : Item(String(n)) { vt = vtbl; }
};

struct Value {
    KStr first;
    Item *second;
    Value(const StrBase &k, Item *const &v) : first(k), second(v) {}
    ~Value();
};
extern "C" void pair_destruct_RemoteCommand(Value *) throw();
inline Value::~Value() { pair_destruct_RemoteCommand(this); }

struct Node {
    int color;
    Node *parent;
    Node *left;
    Node *right;
    Value v;
};

struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
    Value &operator*() const { return node->v; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }

struct IterO : Iter {
    IterO(const Iter &o);
};
extern "C" void tree_copyIterator_RemoteCommand(IterO *, const Iter *) throw();
inline IterO::IterO(const Iter &o) { tree_copyIterator_RemoteCommand(this, &o); }

struct Map;
extern "C" Iter tree_find_RemoteCommand(Map *, const String &) throw();
// The _Rb_tree_iterator(_Link_type) constructor, called out of line: the hidden return slot goes in a0 and the
// header node in a1, loaded straight into the argument register (no inline-parameter pseudo).
extern "C" Iter tree_makeIterator_RemoteCommand(Node *) throw();
extern "C" Iter tree_lowerBound_RemoteCommand(Map *, const String &) throw();
extern "C" Iter tree_insertNear_RemoteCommand(Map *, IterO pos, const Value &) throw();
extern "C" Item *&map_get_RemoteCommand(Map *, const String &) throw();

struct Map {
    Node *header;
    size_t count;
    static Node *get_node() {
        void *h = malloc(0x18);
        if (h == 0)
            h = malloc_alloc_oom_malloc(0x18);
        return (Node *)h;
    }
    void init(const MAlloc &) {
        header = 0;
        header = get_node();
        header->color = 0;
        header->parent = 0;
        count = 0;
        header->left = header;
        header->right = header;
    }
    Iter find(const String &k) { return tree_find_RemoteCommand(this, k); }
    Iter end() { return Iter(header); }
    Iter end_ctor() { return tree_makeIterator_RemoteCommand(header); }
    Iter lower_bound(const String &k) { return tree_lowerBound_RemoteCommand(this, k); }
    Iter insert(Iter pos, const Value &v) { return tree_insertNear_RemoteCommand(this, pos, v); }
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<Item **> VIter;

struct Vec;
extern "C" void vector_insert_RemoteCommand(Vec *, VIter, Item *const &) throw();
extern "C" void vector_pushBack_RemoteCommand(Vec *, Item *const &) throw();
struct Vec {
    Item **start;
    Item **finish;
    Item **eos;
    VIter end() { return VIter(finish); }
};

struct Sub { s32 a[3]; };
extern "C" void _ZNSt6vectorISsSaISsEEC1ERKS0_(Sub *, const Alloc *) throw();

struct Owner;
struct Mgr {
    s32 m0;
    Vec v;
    Map map;
    char pad[0x11C - 0x18];
    Owner *owner;
    Sub sub;
    void *m12C;
};

struct Base;
struct Owner {
    s32 m0;
    Base *m4;
    Mgr *m8;
    s32 mC;
    s32 m10;
    s32 m14;
};

struct DequeIt {
    s32 *cur, *first, *last;
    s32 **node;
    void zero() { cur = 0; first = 0; last = 0; node = 0; }
};
struct Deque {
    s32 **map;
    size_t map_size;
    DequeIt start;
    DequeIt finish;
    void init(const Alloc &);
};
extern "C" void _ZNSt15_Deque_iteratorISsRSsPSsEC1Ev(DequeIt *) throw();
extern "C" void _ZNSt11_Deque_baseISsSaISsEE17_M_initialize_mapEj(Deque *, size_t) throw();
inline void Deque::init(const Alloc &)
{
    map = 0;
    map_size = 0;
    start.zero();
    _ZNSt15_Deque_iteratorISsRSsPSsEC1Ev(&finish);
    _ZNSt11_Deque_baseISsSaISsEE17_M_initialize_mapEj(this, 0);
}
extern "C" void deque_construct_String(Deque *, const Alloc *) throw();
extern "C" void deque_construct_base_String(Deque *, const Alloc *, size_t) throw();

struct Base {
    void *vt;
    s32 m4;
    s32 m8;
    s32 mC;
    Deque dq;
};
struct Base2 : Base {
    Deque dq2;
};
extern "C" void RemoteConnection_open(Base *) throw();

static inline void vinit(Mgr *m, const VAlloc &)
{
    m->v.start = 0;
    m->v.finish = 0;
    m->v.eos = 0;
}

static inline void item_init(Item *p, const String &s)
{
    RemoteCommand_construct_base(p, s);
}

static inline Item *make_item(const char *const name, void *const vt)
{
    Item *p = (Item *)operator_new(0x1C);
    item_init(p, String(name));
    p->vt = vt;
    return p;
}

static inline void add(Owner *o, Item *p)
{
    Mgr *m = o->m8;
    if (m->map.find(p->name()) == m->map.end_ctor()) {
        map_get_RemoteCommand(&m->map, p->name()) = p;
        vector_pushBack_RemoteCommand(&m->v, p);
    }
}

extern "C" void RemoteConsole_initialize(Owner *self)
{
    Mgr *m;

    self->mC = 0;
    m = (Mgr *)operator_new(0x130);
    vinit(m, VAlloc());
    m->map.init(MAlloc());
    _ZNSt6vectorISsSaISsEEC1ERKS0_(&m->sub, &Alloc());
    m->owner = self;
    m->m12C = 0;
    self->m8 = m;
    self->m10 = 0;
    self->m14 = 0;

    {
        Item *p = make_item(D_007138C0, RemoteCommand_Reset_vtable);
        Mgr *m = self->m8;
        if (m->map.find(p->name()) == m->map.end()) {
            const String &k = p->name();
            Iter i = m->map.lower_bound(k);
            if (i == m->map.end_ctor() || k.compare((*i).first) < 0)
                i = m->map.insert(i, Value(k, 0));
            Item *&r = (*i).second;
            r = p;
            Item *const &x = p;
            if (m->v.finish != m->v.eos) {
                new (m->v.finish) Item *(x);
                ++m->v.finish;
            } else
                vector_insert_RemoteCommand(&m->v, m->v.end(), x);
        }
    }
    add(self, make_item(D_007138C8, RemoteCommand_List_vtable));
    add(self, make_item(D_007138D0, RemoteCommand_Help_vtable));
    add(self, make_item(D_007138D8, RemoteCommand_UnknownCommand_vtable));
    add(self, make_item(D_007138E0, RemoteCommand_TexDb_vtable));

    if (game_consoleLink == 2) {
        Base2 *x = (Base2 *)operator_new(0x60);
        x->vt = RemoteConnection_vtable;
        {
            Deque *const d = &x->dq;
            const Alloc &a = Alloc();
            x->dq.map = 0;
            x->dq.map_size = 0;
            x->dq.start.cur = 0;
            x->dq.start.first = 0;
            x->dq.start.last = 0;
            x->dq.start.node = 0;
            _ZNSt15_Deque_iteratorISsRSsPSsEC1Ev(&x->dq.finish);
            _ZNSt11_Deque_baseISsSaISsEE17_M_initialize_mapEj(d, 0);
        }
        x->m8 = 0;
        x->mC = 1;
        x->vt = CDeci2Connect_vtable;
        deque_construct_String(&x->dq2, &Alloc());
        self->m4 = x;
    } else {
        Base *y = (Base *)operator_new(0x38);
        y->vt = RemoteConnection_vtable;
        deque_construct_base_String(&y->dq, &Alloc(), 0);
        y->m8 = 0;
        y->mC = 1;
        y->vt = RemoteConnection_Null_vtable;
        self->m4 = y;
    }
    RemoteConnection_open(self->m4);
}
