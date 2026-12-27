#include "common.h"
typedef unsigned int size_t;

extern "C" s32 memcmp(const void *a, const void *b, size_t n) throw();

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String;
extern "C" void string_constructWithCString(String *s, const char *str, const Alloc &a) throw();
extern "C" void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
extern "C" void allocator_destruct_Char(Alloc *a) throw();
extern "C" void allocator_destruct_base_Char(void *a) throw();

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

struct Rep { size_t len, cap; s32 ref; void dispose(const Alloc &a) { string_Rep_M_dispose(this, a); } };
struct Hider { char *p; ~Hider() { allocator_destruct_base_Char(this); } };
struct Str {
    char *p;
    char *data() const { return p; }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    size_t size() const { return rep()->len; }
    s32 compare(const Str &str) const
    {
        size_t sz = size();
        size_t osz = str.size();
        s32 r = memcmp(data(), str.data(), min(sz, osz));
        if (!r)
            r = sz - osz;
        return r;
    }
};
inline bool operator==(const Str &a, const Str &b) { return a.compare(b) == 0; }
struct String {
    Hider h;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, a); }
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    ~String() { Alloc a; rep()->dispose(a); allocator_destruct_Char(&a); }
    const Str &str() const { return *(const Str *)this; }
} __attribute__((aligned(16)));


template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    Str &operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<Str *> iterator;
template <typename I> inline bool operator!=(const __normal_iterator<I> &a, const __normal_iterator<I> &b) { return a.base() != b.base(); }
struct Vec {
    Str *start, *finish, *eos;
    iterator begin() { return iterator(start); }
    iterator end() { return iterator(finish); }
};
extern "C" Vec *D_00698020;

// Returns 1 if std::string(name) is in the std::vector<std::string> *D_00698020, else 0.
// The loop test compares the iterator first and then copies it (the copy is what the body dereferences);
// the iterator must be addressable (taken by reference) so the copy survives as a separate register.
static inline bool more(Str *const &it, Str *&cur)
{
    bool r = it != D_00698020->end().base();
    cur = it;
    return r;
}
/* Tells whether the .bd file with the samples of a piece of music is noted as loaded; the music loader then does not
 * read it. */
extern "C" s32 loadedMusicBanks_contains(const char *name)
{
    String s(name);
    Str *cur;
    for (Str *it = D_00698020->start; more(it, cur); it++)
        if (*cur == s.str())
            return 1;
    return 0;
}
