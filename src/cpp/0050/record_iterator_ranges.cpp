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

extern "C" ThreeIntegers *shopGoodsPanels_copyRange(Iterator<ThreeIntegers> first, Iterator<ThreeIntegers> end,
    ThreeIntegers *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Copies a range of launcher entries into new memory. */
extern "C" QuadwordsAndInteger *vector_uninitializedCopy_StrDemoLauncher(Iterator<QuadwordsAndInteger> first, Iterator<QuadwordsAndInteger> end,
    QuadwordsAndInteger *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<Record112> vector_copy_Transmitter(Iterator<Record112> first, Iterator<Record112> end,
    Iterator<Record112> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<TwoIntegers> I3dJobList_copy(Iterator<TwoIntegers> first, Iterator<TwoIntegers> end,
    Iterator<TwoIntegers> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Copies monkey entries into new memory when the vector grows. */
extern "C" Record48 *vector_uninitializedCopy_MonkeyMapEntry(Iterator<Record48> first, Iterator<Record48> end,
    Record48 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}



/* Copies a range of points into new memory when their list grows. */
extern "C" Iterator<Record16> vector_uninitializedCopy_ZonePoint(Iterator<Record16> first, Iterator<Record16> end,
    Iterator<Record16> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<TwoFloats> vector_copy_VibrationKey(Iterator<TwoFloats> first, Iterator<TwoFloats> end,
    Iterator<TwoFloats> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Copies a range of joint turns into fresh memory while the list of a monkey grows. */
extern "C" Iterator<Record80> vector_uninitializedCopy_JointTurn(Iterator<Record80> first, Iterator<Record80> end,
    Iterator<Record80> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Copies spans into new memory while their list grows. */
extern "C" Record48 *vector_uninitializedCopy_PathSequenceSpan(Iterator<Record48> first, Iterator<Record48> end,
    Record48 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Copies effect events into new memory while their list grows. */
extern "C" Record80 *vector_uninitializedCopy_PathSequenceEffect(Iterator<Record80> first, Iterator<Record80> end,
    Record80 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Copies sound events into new memory while their list grows. */
extern "C" Record48 *vector_uninitializedCopy_PathSequenceSound(Iterator<Record48> first, Iterator<Record48> end,
    Record48 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

extern "C" Iterator<Record48> BodySphere_copyRange(Iterator<Record48> first, Iterator<Record48> end,
    Iterator<Record48> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Copies a range of stop requests into fresh memory while their list grows. */
extern "C" Iterator<Record80> vector_uninitializedCopy_SoundStopRequest(Iterator<Record80> first, Iterator<Record80> end,
    Iterator<Record80> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Copies a range of sounds of the surroundings into fresh memory. */
extern "C" Iterator<Record112> vector_copy_EnvSe(Iterator<Record112> first, Iterator<Record112> end,
    Iterator<Record112> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Library code: copies a range of light settings into fresh memory while the vector grows. */
extern "C" Iterator<Record80> vector_copy_LightParam(Iterator<Record80> first, Iterator<Record80> end,
    Iterator<Record80> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Library code: copies a range of spring settings into fresh memory while the vector grows. */
extern "C" Iterator<Record96> vector_copy_SpringParam(Iterator<Record96> first, Iterator<Record96> end,
    Iterator<Record96> dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Copies regions one after the other into fresh memory when their list grows. */
extern "C" Record96 *vector_copy_SubCameraEntityArea(Iterator<Record96> first, Iterator<Record96> end,
    Record96 *dest, NonTrivialCopy) throw() {
    return copy_range(first, end, dest);
}

/* Overwrites a range of ribbon points with one value; part of inserting points. */
extern "C" void vector_fill_RibbonSampleIterator(Iterator<Record32> first, Iterator<Record32> end,
    const Record32 &value) {
    fill_range(first, end, value);
}
