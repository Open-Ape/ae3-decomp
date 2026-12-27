#include "common.h"

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Pair { s32 a; s32 b; };

template <typename T>
struct NormalIter {
    T *cur;
    NormalIter &operator++() { ++cur; return *this; }
    T &operator*() const { return *cur; }
    T *base() const { return cur; }
};

template <typename T>
inline bool operator!=(const NormalIter<T> &l, const NormalIter<T> &r) { return l.base() != r.base(); }

template <typename T1, typename T2>
inline void Construct(T1 *p, const T2 &v) { new ((void *)p) T1(v); }

/* Copies the records of the pages of a font to new memory when their vector has to grow. */
extern "C" Pair *FontPageVector_copyNew(NormalIter<Pair> first, NormalIter<Pair> last, Pair *result)
{
    Pair *cur = result;
    for (; first != last; ++first, ++cur)
        Construct(&*cur, *first);
    return cur;
}
