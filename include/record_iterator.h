#ifndef AE3_RECORD_ITERATOR_H
#define AE3_RECORD_ITERATOR_H
#include "common.h"

inline void *operator new(unsigned int, void *address) throw() { return address; }

namespace record_range {
struct NonTrivialCopy {};
struct RandomAccess {};

template <class T>
class Iterator {
    T *current;
public:
    explicit Iterator(T *const &p) : current(p) {}
    T *const &base() const { return current; }
    T &operator*() const { return *current; }
    Iterator &operator++() { ++current; return *this; }
};

template <class T>
inline bool operator!=(const Iterator<T> &lhs, const Iterator<T> &rhs) {
    return lhs.base() != rhs.base();
}

template <class T>
inline void construct(T *dest, const T &value) {
    new (dest) T(value);
}

template <unsigned N>
struct Quadwords { s128 words[N]; };

struct SingleQuadword { s128 value; };

struct TwoIntegers {
    s32 x, y;
    TwoIntegers(const TwoIntegers &other) : x(other.x), y(other.y) {}
};
struct ThreeIntegers {
    s32 x, y, z;
    ThreeIntegers(const ThreeIntegers &other) : x(other.x), y(other.y), z(other.z) {}
};
struct TwoFloats {
    f32 x, y;
    TwoFloats(const TwoFloats &other) : x(other.x), y(other.y) {}
};
struct FloatAndQuadword {
    f32 value;
    s128 word;
    FloatAndQuadword(const FloatAndQuadword &other) : value(other.value), word(other.word) {}
};
struct QuadwordsAndInteger {
    Quadwords<2> words;
    s32 value;
    QuadwordsAndInteger(const QuadwordsAndInteger &other) : words(other.words), value(other.value) {}
};
}
#endif
