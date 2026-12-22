#include "common.h"

/* The compiler's own routine that sets up and tears down this file's global objects, a deque of strings and a string.
   The classes follow libstdc++'s std::deque and std::string; the calls are the copies the compiler did not inline. */
struct Allocator {
    Allocator() throw() {}
    Allocator(const Allocator &) throw() {}
    ~Allocator() throw();
};
struct StringRep {
    u32 length, capacity;
    s32 references;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ++references; return refdata(); }
};
struct String {
    char *data;
};
struct Iterator;

extern "C" {
/* matching device: the deque helpers are declared with their class types and throw(); the definitions use plain pointers. */
void func_004A0488(Iterator *, String **) throw();
void func_004A04A0(Iterator *) throw();
void func_004A04B4(Iterator *, const Iterator *) throw();
void func_004A04D8(void *) throw();
void func_004A052C(void *, u32) throw();
void func_00626C68(void *) throw();
void func_00626C70(const Allocator *) throw();
void func_00626D48(StringRep *, const Allocator &) throw();
void func_006271F8(String *) throw();
extern StringRep D_00772900;
}
inline Allocator::~Allocator() throw() { func_00626C70(this); }

/* matching device: the size keeps the deque's unused allocator in its own stack slot. */
struct NodeAllocator {
    char state[16];
    NodeAllocator() throw() {}
    ~NodeAllocator() throw() {}
};

struct Iterator {
    String *current, *first, *last;
    String **node;
    Iterator() {}
    Iterator(const Iterator &o) { func_004A04B4(this, &o); }
    Iterator(String *c, String *f, String *l, String **n) : current(c), first(f), last(l), node(n) {}
    bool operator!=(const Iterator &o) const { return current != o.current; }
    String &operator*() const { return *current; }
    void setNode(String **n) { func_004A0488(this, n); }
    Iterator &operator++()
    {
        ++current;
        if (current == last) {
            setNode(node + 1);
            current = first;
        }
        return *this;
    }
    void clear() { current = 0; first = 0; last = 0; node = 0; }
};

static inline void destroyRange(Iterator first, Iterator last)
{
    for (; first != last; ++first)
        func_006271F8(&*first);
}

struct Deque;
extern "C" Deque D_0063D840;

struct Deque {
    String **map;
    u32 mapSize;
    Iterator start, finish;
    void construct(const NodeAllocator &);
    void destroy()
    {
        Iterator first(start.current, start.first, start.last, start.node);
        Iterator last(finish);
        destroyRange(first, last);
        func_004A04D8(this);
    }
};
struct Text {
    char *data;
    void construct(const Allocator &)
    {
        data = D_00772900.refcopy();
    }
    Allocator allocator() const { return Allocator(); }
    void destroy()
    {
        func_00626D48((StringRep *)data - 1, allocator());
        func_00626C68(this);
    }
};

extern "C" {
extern Text D_0063D868;
}

/* matching device: name the global object for its start iterator, so the address is a constant as in retail. */
inline void Deque::construct(const NodeAllocator &)
{
    map = 0;
    mapSize = 0;
    D_0063D840.start.clear();
    func_004A04A0(&finish);
    func_004A052C(this, 0);
}

extern "C" void func_0016F370(s32 initialize, s32 priority)
{
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0) {
        D_0063D840.construct(NodeAllocator());
        D_0063D868.construct(Allocator());
    }
    if (((priority ^ 0xFFFF) | initialize) == 0) {
        D_0063D868.destroy();
        Deque *deque = &D_0063D840;
        /* matching device: keep the deque's address in one register. */
        __asm__("" : "+r"(deque));
        deque->destroy();
    }
}
