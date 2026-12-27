// deque_median_Octaword: std::__median(a, b, c, comp) (GCC 3.2 libstdc++ shape) for elements whose first member is a C
// string; the comparator builds two std::string temporaries and compares them (string_compare = string::compare).
#include "common.h"

struct Alloc { Alloc() {} ~Alloc(); char pad; } __attribute__((aligned(16)));
struct String;
extern "C" {
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void string_destruct(String *s) throw();
s32 string_compare(const String *a, const String *b) throw();
}
inline Alloc::~Alloc() { allocator_destruct_Char(this); }

struct String {
    char *p;
    String(const char *s) { Alloc a; string_constructWithCString(this, s, &a); }
    ~String() { string_destruct(this); }
    s32 compare(const String &o) const { return string_compare(this, &o); }
} __attribute__((aligned(16)));

inline bool operator<(const String &a, const String &b) { return a.compare(b) < 0; }

struct Elem { char name[1]; };

struct Less {
    bool operator()(const Elem &a, const Elem &b) const { return String(a.name) < String(b.name); }
};

template <typename _Tp, typename _Compare>
inline const _Tp &__median(const _Tp &__a, const _Tp &__b, const _Tp &__c, _Compare __comp)
{
    if (__comp(__a, __b))
        if (__comp(__b, __c))
            return __b;
        else if (__comp(__a, __c))
            return __c;
        else
            return __a;
    else if (__comp(__a, __c))
        return __a;
    else if (__comp(__b, __c))
        return __c;
    else
        return __b;
}

extern "C" const Elem &deque_median_Octaword(const Elem &a, const Elem &b, const Elem &c, Less comp)
{
    return __median(a, b, c, comp);
}
