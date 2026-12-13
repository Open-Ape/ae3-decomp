#include "record_iterator.h"

using namespace record_range;

template <class T>
static inline __attribute__((always_inline))
T *copy_range(Iterator<T> first, Iterator<T> end, T *dest) {
    for (; first != end; ++first, ++dest)
        construct(dest, *first);
    return dest;
}

template <class T>
static inline __attribute__((always_inline))
Iterator<T> copy_range(Iterator<T> first, Iterator<T> end, Iterator<T> dest) {
    T *out = dest.base();
    for (; first != end; ++first, ++out)
        construct(out, *first);
    return Iterator<T>(out);
}

template <class T>
static inline __attribute__((always_inline))
void fill_range(Iterator<T> first, Iterator<T> end, const T &value) {
    for (; first != end; ++first)
        *first = value;
}

typedef Quadwords<1> Record16;
typedef Quadwords<2> Record32;
typedef Quadwords<3> Record48;
typedef Quadwords<5> Record80;
typedef Quadwords<6> Record96;
typedef Quadwords<7> Record112;
typedef Quadwords<8> Record128;

extern "C" SingleQuadword *func_00463310(Iterator<SingleQuadword> first, Iterator<SingleQuadword> end,
    SingleQuadword *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" ThreeIntegers *func_004EB45C(Iterator<ThreeIntegers> first, Iterator<ThreeIntegers> end,
    ThreeIntegers *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" QuadwordsAndInteger *func_004EF63C(Iterator<QuadwordsAndInteger> first, Iterator<QuadwordsAndInteger> end,
    QuadwordsAndInteger *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<Record112> func_004F1FC0(Iterator<Record112> first, Iterator<Record112> end,
    Iterator<Record112> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<TwoIntegers> func_0050C1FC(Iterator<TwoIntegers> first, Iterator<TwoIntegers> end,
    Iterator<TwoIntegers> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Record48 *func_0050DEF4(Iterator<Record48> first, Iterator<Record48> end,
    Record48 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<FloatAndQuadword> func_00510F9C(Iterator<FloatAndQuadword> first, Iterator<FloatAndQuadword> end,
    Iterator<FloatAndQuadword> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" void func_00513E3C(Iterator<Record48> first, Iterator<Record48> end,
    const Record48 &value) {
    fill_range(first, end, value);
}

extern "C" Record48 *func_00513EF4(Iterator<Record48> first, Iterator<Record48> end,
    Record48 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Record48 *func_00513F40(Iterator<Record48> first, Iterator<Record48> end,
    Record48 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" QuadwordsAndInteger *func_0051595C(Iterator<QuadwordsAndInteger> first, Iterator<QuadwordsAndInteger> end,
    QuadwordsAndInteger *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<SingleQuadword> func_00515F0C(Iterator<SingleQuadword> first, Iterator<SingleQuadword> end,
    Iterator<SingleQuadword> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<Record16> func_00519B6C(Iterator<Record16> first, Iterator<Record16> end,
    Iterator<Record16> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Record128 *func_0051BEFC(Iterator<Record128> first, Iterator<Record128> end,
    Record128 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<TwoFloats> func_005229B8(Iterator<TwoFloats> first, Iterator<TwoFloats> end,
    Iterator<TwoFloats> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<Record80> func_00563770(Iterator<Record80> first, Iterator<Record80> end,
    Iterator<Record80> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Record48 *func_00573D98(Iterator<Record48> first, Iterator<Record48> end,
    Record48 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Record80 *func_00573E18(Iterator<Record80> first, Iterator<Record80> end,
    Record80 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Record48 *func_00573EA8(Iterator<Record48> first, Iterator<Record48> end,
    Record48 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<Record48> func_005B2F68(Iterator<Record48> first, Iterator<Record48> end,
    Iterator<Record48> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<Record80> func_005B7D50(Iterator<Record80> first, Iterator<Record80> end,
    Iterator<Record80> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<Record112> func_005D87DC(Iterator<Record112> first, Iterator<Record112> end,
    Iterator<Record112> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<Record80> func_005E7E9C(Iterator<Record80> first, Iterator<Record80> end,
    Iterator<Record80> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<Record96> func_005E7EF8(Iterator<Record96> first, Iterator<Record96> end,
    Iterator<Record96> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Record96 *func_006152C0(Iterator<Record96> first, Iterator<Record96> end,
    Record96 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" void func_00619BD0(Iterator<Record32> first, Iterator<Record32> end,
    const Record32 &value) {
    fill_range(first, end, value);
}
