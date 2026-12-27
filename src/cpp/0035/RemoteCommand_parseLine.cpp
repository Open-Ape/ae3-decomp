#include "common.h"

extern "C" char D_007138B8[];
extern "C" s32 std_throw_out_of_range(const char *) throw();

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
struct Rep;
struct Str;
extern "C" void string_constructCopy(Str *a, const Str *b) throw();
extern "C" void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
extern "C" void allocator_destruct_Char(Alloc *a) throw();
extern "C" void allocator_destruct_base_Char(void *a) throw();
extern "C" s32 string_destruct(Str *a) throw();
extern "C" Str *string_assign(Str *a, const Str &b) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct Rep { s32 len, cap, ref; void dispose(const Alloc &a) { string_Rep_M_dispose(this, a); } };
struct Hider { char *p; ~Hider() { allocator_destruct_base_Char(this); } };
struct Str {
    Hider h;
    Str(const Str &o) { string_constructCopy(this, &o); }
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    Alloc get_allocator() const { return *(const Alloc *)&h; }
    ~Str() { rep()->dispose(get_allocator()); }
    Str &operator=(const Str &o) { string_assign(this, o); return *this; }
};

inline void destroy(Str *p) { string_destruct(p); }

struct false_type {};
struct Iter {
    Str *cur;
    Iter() {}
    explicit Iter(Str *const &p) : cur(p) {}
    Str &operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
    Str *const &base() const { return cur; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }
inline int operator-(const Iter &a, const Iter &b) { return a.base() - b.base(); }

template <class I> inline void destroy_aux(I first, I last, false_type)
{
    for (; first != last; ++first) destroy(&*first);
}
template <class I> inline void destroy_range(I first, I last)
{
    destroy_aux(first, last, false_type());
}
template <class T> inline T *copy_ptr(T *first, T *last, T *out)
{
    for (int n = last - first; n > 0; --n) { *out = *first; ++first; ++out; }
    return out;
}
inline Iter copy_range(Iter first, Iter last, Iter out)
{
    return Iter(copy_ptr(first.base(), last.base(), out.base()));
}

extern "C" void vector_destroyPointers_String(Str *a, Str *b, s32 c) throw();
extern "C" void StringVector_free(Str *a, s32 n) throw();

struct Vec {
    Str *start, *finish, *eos;
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
    int size() const { return finish - start; }
    ~Vec() { vector_destroyPointers_String(start, finish, 0); StringVector_free(start, eos - start); }
    Iter erase(Iter first, Iter last)
    {
        Iter i(copy_range(last, end(), first));
        destroy_range(i, end());
        finish = finish - (last - first);
        return first;
    }
    void clear() { erase(begin(), end()); }
};
extern "C" Vec *vector_assign_String(Vec *a, const Vec &b) throw();

extern "C" Vec text_split(Str s, s32 c) throw();

struct Obj {
    s32 x;
    Str name;
    Vec vec;
};

/* Keeps the part of a received line in front of the first | and its words, before the command runs. */
extern "C" void RemoteCommand_parseLine(Obj *self, const Str &arg)
{
    Str &name = self->name;
    Str a(arg);
    Vec v = text_split(a, 0x7C);
    if (v.size() == 0)
        std_throw_out_of_range(D_007138B8);
    name = *v.start;
    self->vec.clear();
    vector_assign_String(&self->vec, text_split(name, 0x20));
}
