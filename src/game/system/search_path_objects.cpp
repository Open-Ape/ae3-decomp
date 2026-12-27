/*
 * Creates and destroys the global objects of search_path.cpp before and after main. The compiler writes such functions by itself,
 * but ours tests the arguments once for each object and the game's once for both, so they are written out here, with the
 * parts of std::deque and std::string that they need.
 */
#include "common.h"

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
void _ZNSt15_Deque_iteratorISsRSsPSsE11_M_set_nodeEPS1_(Iterator *, String **) throw();
void _ZNSt15_Deque_iteratorISsRSsPSsEC1Ev(Iterator *) throw();
void _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(Iterator *, const Iterator *) throw();
void _ZNSt11_Deque_baseISsSaISsEED2Ev(void *) throw();
void _ZNSt11_Deque_baseISsSaISsEE17_M_initialize_mapEj(void *, u32) throw();
void allocator_destruct_base_Char(void *) throw();
void allocator_destruct_Char(const Allocator *) throw();
void string_Rep_M_dispose(StringRep *, const Allocator &) throw();
void string_destruct(String *) throw();
extern StringRep D_00772900;               /* the empty string that all empty strings share */
}
inline Allocator::~Allocator() throw() { allocator_destruct_Char(this); }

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
    Iterator(const Iterator &o) { _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(this, &o); }
    Iterator(String *c, String *f, String *l, String **n) : current(c), first(f), last(l), node(n) {}
    bool operator!=(const Iterator &o) const { return current != o.current; }
    String &operator*() const { return *current; }
    void setNode(String **n) { _ZNSt15_Deque_iteratorISsRSsPSsE11_M_set_nodeEPS1_(this, n); }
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
        string_destruct(&*first);
}

struct Deque;
extern "C" Deque effectErrors;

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
        _ZNSt11_Deque_baseISsSaISsEED2Ev(this);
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
        string_Rep_M_dispose((StringRep *)data - 1, allocator());
        allocator_destruct_base_Char(this);
    }
};

extern "C" {
extern Text effectErrors_taken;
}

/* matching device: name the global object for its start iterator, so the address is a constant as in retail. */
inline void Deque::construct(const NodeAllocator &)
{
    map = 0;
    mapSize = 0;
    effectErrors.start.clear();
    _ZNSt15_Deque_iteratorISsRSsPSsEC1Ev(&finish);
    _ZNSt11_Deque_baseISsSaISsEE17_M_initialize_mapEj(this, 0);
}

/* The start of the program calls it with initialize 1, the end with 0; the priority is always 0xFFFF. */
extern "C" void searchPath_initializeObjects(s32 initialize, s32 priority)
{
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0) {
        effectErrors.construct(NodeAllocator());
        effectErrors_taken.construct(Allocator());
    }
    if (((priority ^ 0xFFFF) | initialize) == 0) {
        effectErrors_taken.destroy();
        Deque *deque = &effectErrors;
        /* matching device: keep the deque's address in one register. */
        __asm__("" : "+r"(deque));
        deque->destroy();
    }
}

/* The entries in the lists of constructors and destructors. */
extern "C" void searchPath_construct()
{
    searchPath_initializeObjects(1, 0xFFFF);
}

extern "C" void searchPath_destruct()
{
    searchPath_initializeObjects(0, 0xFFFF);
}

extern "C" {

void string_Rep_M_destroy(StringRep *, const Allocator *);     /* frees the memory of a string */
void string_Alloc_hider_destruct(char **);
extern char *searchPath_folder;                                /* the static text in SearchPath_getNext */

/* Adds to the number and returns what it was before. */
static inline s32 exchangeAndAdd(s32 *number, s32 difference)
{
    s32 before = *number;
    *number += difference;
    return before;
}

/* Destroys that text at the end of the program, if SearchPath_getNext was ever called. */
void searchPath_destroyFolder()
{
    char allocator[16];
    StringRep *rep = (StringRep *)searchPath_folder - 1;
    if (exchangeAndAdd(&rep->references, -1) <= 0)
        string_Rep_M_destroy(rep, (Allocator *)allocator);
    allocator_destruct_Char((Allocator *)allocator);
    string_Alloc_hider_destruct(&searchPath_folder);
}

}
