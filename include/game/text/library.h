#ifndef GAME_TEXT_LIBRARY_H
#define GAME_TEXT_LIBRARY_H

/*
 * The parts of the C++ library (that of GCC 3.2) that the sources of the texts use: std::string and std::list. They have
 * names of their own here because config/ has plain names for the functions of the library. Only what is needed is here;
 * the bodies are as short as the compiler sees them in the original.
 */

#include "game/types.h"

inline void *operator new(u32, void *place) throw() { return place; }

struct String;
struct StringMemory;

extern "C" {
u32 strlen(const char *);
void *memcpy(void *, const void *, u32);
void *memmove(void *, const void *, u32);
s32 memcmp(const void *, const void *, u32) throw();
s32 sprintf(char *, const char *, ...);
void *malloc(u32) throw();
void free(void *);
void *_Znwj(u32);                                               /* operator new */
void _ZdlPv(void *) throw();                                    /* operator delete */
void *malloc_alloc_oom_malloc(u32) throw();                               /* what new does when malloc has nothing left */
void *malloc_alloc_allocate(u32);                                       /* memory for the nodes of lists and trees */

extern StringMemory D_00772900;                                 /* the empty string that all share */
extern const u32 D_0072BFB0;                                    /* the greatest length */
extern const char D_0072BFB4;                                   /* the 0 behind the last letter */
void std_throw_length_error(const char *message);                        /* throws length_error */
void allocator_destruct_Char(void *allocator) throw();                    /* ~allocator */
void allocator_destruct_base_Char(void *holder) throw();                       /* ~_Alloc_hider, for the holder of the pointer */
void string_Alloc_hider_destruct(void *holder) throw();                       /* a second copy of it */
void string_Rep_M_dispose(StringMemory *, const void *allocator) throw(); /* _M_dispose: one user less */
void string_Rep_M_destroy(StringMemory *, const void *allocator) throw(); /* _M_destroy */
void string_construct(String *) throw();                           /* string() */
void string_Alloc_hider_construct(void *holder, char *letters, const void *allocator) throw();
void string_constructCopy(String *, const String &) throw();           /* string(const string &) */
void string_constructWithCString(String *, const char *, const void *allocator) throw(); /* string(const char *) */
void string_destruct(String *) throw();                           /* ~string */
String *string_assignCharsN(String *, const char *, u32 length) throw(); /* assign */
String *string_appendCharsN(String *, const char *, u32 length) throw(); /* append */
String *string_assign(String *, const String &) throw();        /* assign */
String *string_M_replace_safe_constCharRange(String *, char *first, char *last, const char *from, const char *to); /* replace */
}

/* An allocator has no data. Its end is a function of the library, which is called by hand here: with a destructor the compiler
 * would give it another place on the stack. */
struct Allocator {
    Allocator() throw() {}
} __attribute__((aligned(16)));

/* Adds to a number and returns what it was before. */
static inline s32 addTo(s32 *number, s32 value) { s32 before = *number; *number += value; return before; }

/* What stands in front of the letters. Strings with the same letters share them. */
struct StringMemory {
    u32 length, capacity;
    s32 otherUsers;

    char *letters() { return (char *)(this + 1); }
    char *share() { ++otherUsers; return letters(); }
    void release(const void *allocator) { if (addTo(&otherUsers, -1) <= 0) string_Rep_M_destroy(this, allocator); }
};

template <class T> struct isBefore { bool operator()(const T &a, const T &b) const { return a < b; } };

/* std::string. */
struct String {
    char *letters;

    String() { makeEmpty(); }
    String(const char *text, const Allocator &a = Allocator()) { string_constructWithCString(this, text, &a); }
    String(const String &other) { string_constructCopy(this, other); }
    ~String()
    {
        Allocator a;
        string_Rep_M_dispose(memory(), &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }

    void makeEmpty() { Allocator a; letters = D_00772900.share(); allocator_destruct_Char(&a); }
    StringMemory *memory() const { return (StringMemory *)letters - 1; }
    u32 size() const { return memory()->length; }
    const char *c_str() { letters[memory()->length] = D_0072BFB4; return letters; }
    s32 compare(const String &other) const;

    String &operator=(const char *text) { string_assignCharsN(this, text, strlen(text)); return *this; }
    String &operator=(const String &other) { string_assign(this, other); return *this; }
    String &append(const char *text) { string_appendCharsN(this, text, strlen(text)); return *this; }

    /* assign, expanded in place. The text may be a part of the string itself. */
    String &assign(const char *text) { return assign(text, strlen(text)); }
    String &assign(const char *text, u32 length)
    {
        if (length > D_0072BFB0)
            std_throw_length_error("basic_string::assign");
        if (memory()->otherUsers > 0 || isBefore<const char *>()(text, letters)
            || isBefore<const char *>()(letters + size(), text))
            return *string_M_replace_safe_constCharRange(this, letters, letters + size(), text, text + length);
        u32 place = text - letters;
        place >= length ? memcpy(letters, text, length) : place ? memmove(letters, text, length) : 0;
        memory()->length = length;
        letters[length] = D_0072BFB4;
        return *this;
    }
};

/* A string as a local variable, with the allocator that its constructor and its destructor get. */
struct LocalString {
    char *letters;
    Allocator allocator;

    LocalString(const char *text) { string_constructWithCString((String *)this, text, &allocator); }
    ~LocalString()
    {
        string_Rep_M_dispose((StringMemory *)letters - 1, &allocator);
        allocator_destruct_Char(&allocator);
        allocator_destruct_base_Char(this);
    }
    operator String &() { return *(String *)this; }
};

/* The same string as a local variable whose end is expanded in place: the last user frees the letters. */
struct LocalStringInPlace {
    char *letters;
    Allocator allocator;

    LocalStringInPlace(const char *text) { string_constructWithCString((String *)this, text, &allocator); }
    ~LocalStringInPlace()
    {
        Allocator a;
        StringMemory *memory = (StringMemory *)letters - 1;
        memory->release(&a);
        allocator_destruct_Char(&a);
        string_Alloc_hider_destruct(this);
    }
    operator const String &() const { return *(const String *)this; }
};

/* The end of a string that is a member: the library's destructor as the compiler puts it into a function. The second one has
 * _M_dispose in place too. */
static inline void endString(String *self)
{
    Allocator a;
    string_Rep_M_dispose(self->memory(), &a);
    allocator_destruct_Char(&a);
    string_Alloc_hider_destruct(self);
}

static inline void endStringInPlace(String *self)
{
    Allocator a;
    self->memory()->release(&a);
    allocator_destruct_Char(&a);
    string_Alloc_hider_destruct(self);
}

template <class T> inline const T &smaller(const T &a, const T &b) { if (b < a) return b; return a; }

inline s32 String::compare(const String &other) const
{
    u32 length = size();
    u32 otherLength = other.size();
    s32 result = memcmp(letters, other.letters, smaller(length, otherLength));
    if (!result)
        result = length - otherLength;
    return result;
}

extern "C" String string_concat(const String &, const String &) throw();
inline String operator+(const String &a, const String &b) { return string_concat(a, b); }
inline String operator+(const String &a, const char *b)
{
    String sum(a);
    sum.append(b);
    return sum;
}

inline bool operator==(const String &a, const String &b) { return a.compare(b) == 0; }

/* std::list: a ring of nodes. The node without a value is the end. */
struct ListLink {
    ListLink *next, *previous;
};

template <class T>
struct ListNode : ListLink {
    T value;
};

struct ListPlace {
    ListLink *node;

    ListPlace() {}
    ListPlace(ListLink *node) : node(node) {}
    bool operator==(const ListPlace &other) const { return node == other.node; }
    bool operator!=(const ListPlace &other) const { return node != other.node; }
};

template <class T>
struct ListIterator : ListPlace {
    ListIterator() {}
    ListIterator(ListNode<T> *node) : ListPlace(node) {}
    ListIterator(const ListIterator &other) : ListPlace(other.node) {}
    T &operator*() const { return ((ListNode<T> *)node)->value; }
    ListIterator &operator++() { node = node->next; return *this; }
};

/* A value as a struct, for the lists whose nodes the compiler copies that way. */
template <class T>
struct Held {
    T value;
    Held(const T &value) : value(value) {}
    Held(const Held &other) : value(other.value) {}
};

template <class T, class V> inline void makeCopy(T *place, const V &value) { new ((void *)place) T(value); }

template <class T>
struct List {
    typedef ListIterator<T> iterator;

    ListNode<T> *head;

    static void *operator new(u32 size) { return _Znwj(size); }
    List(const Allocator & = Allocator())
    {
        ListNode<T> *node = (ListNode<T> *)malloc_alloc_allocate(sizeof(ListNode<T>));
        head = node;
        node->next = node;
        node->previous = node;
    }

    /* The constructor of the library. */
    void construct(const Allocator & = Allocator())
    {
        ListNode<T> *node = (ListNode<T> *)malloc(sizeof(ListNode<T>));
        if (node == 0)
            node = (ListNode<T> *)malloc_alloc_oom_malloc(sizeof(ListNode<T>));
        head = node;
        node->next = node;
        node->previous = node;
    }

    iterator begin() { return (ListNode<T> *)head->next; }
    iterator end() { return head; }

    ListNode<T> *createNode(const T &value)
    {
        ListNode<T> *node = (ListNode<T> *)malloc_alloc_allocate(sizeof(ListNode<T>));
        makeCopy(&node->value, value);
        return node;
    }

    iterator link(iterator place, ListNode<T> *node)
    {
        node->next = place.node;
        node->previous = place.node->previous;
        place.node->previous->next = node;
        place.node->previous = node;
        return node;
    }

    iterator insert(iterator place, const T &value)
    {
        ListNode<T> *node = createNode(value);
        node->next = place.node;
        node->previous = place.node->previous;
        place.node->previous->next = node;
        place.node->previous = node;
        return node;
    }

    iterator erase(iterator place)
    {
        ListLink *next = place.node->next;
        ListLink *previous = place.node->previous;
        ListNode<T> *node = (ListNode<T> *)place.node;
        previous->next = next;
        next->previous = previous;
        free(node);
        return iterator((ListNode<T> *)next);
    }
};

#endif
