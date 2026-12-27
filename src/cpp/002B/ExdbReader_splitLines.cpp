// ExdbReader_splitLines: splits the text buffer (buf, len) into lines; each finished line is pushed onto a
// std::vector<std::string>. Lines are kept once D_006F8E08 has been seen; after that, a line containing
// D_006F8E10 ends the scan. GCC 3.2 COW std::string and vector::push_back shapes.
#include "common.h"

typedef unsigned int size_t;
extern "C" size_t strlen(const char *);

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
extern "C" void allocator_destruct_Char(Alloc *a) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct Rep {
    s32 len, cap, ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;

struct Hider {
    char *p;
    Hider() {}
    Hider(char *d, const Alloc &) : p(d) {}
};

struct Str;
extern "C" {
void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
void allocator_destruct_base_Char(Str *s) throw();
void string_M_mutate(Str *s, u32 pos, u32 n1, u32 n2) throw();
s32 string_findCharsN(const Str *s, const char *str, u32 pos, u32 n) throw();
void string_replaceRepeatedChar(Str *s, char *i1, char *i2, u32 n, char c) throw();
void string_constructCopy(Str *s, const Str &o) throw();
}

struct Str {
    Hider h;
    Str() : h(D_00772900.refcopy(), Alloc()) {}
    Str(const Str &o) { string_constructCopy(this, o); }
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    Alloc get_allocator() const { return *(const Alloc *)&h; }
    u32 size() const { return rep()->len; }
    char *iend() { return h.p + size(); }
    void clear() { string_M_mutate(this, 0, size(), 0); }
    s32 find(const char *s) const { return string_findCharsN(this, s, 0, strlen(s)); }
    void push_back(char c) { string_replaceRepeatedChar(this, iend(), iend(), 1, c); }
    ~Str() { string_Rep_M_dispose(rep(), get_allocator()); allocator_destruct_base_Char(this); }
};

inline void *operator new(size_t, void *p) throw() { return p; }

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<Str *> iterator;

template <class T1, class T2>
inline void _Construct(T1 *p, const T2 &v) { new ((void *)p) T1(v); }

struct VecBase {
    Str *_M_start;
    Str *_M_finish;
    Str *_M_end_of_storage;
};

struct Vec;
extern "C" void _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(Vec *v, iterator pos, const Str &x) throw();

struct Vec : VecBase {
    iterator end() { return iterator(_M_finish); }
    void _M_insert_aux(iterator pos, const Str &x) { _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(this, pos, x); }
    void push_back(const Str &x)
    {
        if (_M_finish != _M_end_of_storage) {
            _Construct(_M_finish, x);
            ++_M_finish;
        } else {
            _M_insert_aux(end(), x);
        }
    }
};

struct Text {
    u8 *buf;
    s32 pad4;
    s32 len;
    Vec lines;
};

extern "C" char D_006F8E08[];
extern "C" char D_006F8E10[];
extern "C" void ExdbReader_doNothingAfterSplit(Text *t) throw();

extern "C" void ExdbReader_splitLines(Text *self)
{
    Str s;
    s32 i;
    s32 found = 0;
    u8 *p;

    s.clear();
    p = self->buf;
    for (i = 0; i < self->len; i++, p++) {
        u8 c = *p;
        /* Written as a difference: this keeps the newline as the first operand of the comparison. */
        s32 difference = '\n' - c;
        if (difference == 0) {
            Vec *v = &self->lines;
            if (self->lines._M_finish != self->lines._M_end_of_storage) {
                _Construct(self->lines._M_finish, s);
                ++self->lines._M_finish;
            } else {
                v->_M_insert_aux(self->lines.end(), s);
            }
            if (~s.find(D_006F8E08)) {
                found = 1;
            } else if (found == 1 && ~s.find(D_006F8E10)) {
                break;
            }
            s.clear();
        } else {
            s.push_back(c);
        }
    }
    ExdbReader_doNothingAfterSplit(self);
}
