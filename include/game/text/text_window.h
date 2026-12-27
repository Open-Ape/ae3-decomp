#ifndef GAME_TEXT_TEXT_WINDOW_H
#define GAME_TEXT_TEXT_WINDOW_H

/*
 * The codes of letters, and a test of fonts (src/game/text/text_window.cpp).
 *
 * The texts of the game are UTF-8. A label turns them into letters of 16 bits (Unicode) with textCode_fromUtf8. A font for
 * Japanese has its letters in the order of the standard JIS X 0208: textCode_unicodeToJis and textCode_jisToIndex give the place.
 *
 * FontTest is what is left of a test. The text system still makes one and updates it, but nothing sets its switches or gives
 * it a message, so it shows nothing.
 */

#include "game/text/library.h"

extern "C" {
/* The place of a letter in a font: 94 letters for each row of JIS. 0 for a code outside of the standard as well. */
s32 textCode_jisToIndex(u16 jis);
/* 0 if JIS does not have the letter. */
s32 textCode_unicodeToJis(u16 code);
s32 textCode_toAscii(s32 code);
s32 textCode_isBackslashOrTilde(u16 code);
/* Both sizes are bytes. "to" needs two bytes more than the capacity, for the 0 at the end. */
void textCode_fromUtf8(const u8 *from, s32 size, u16 *to, s32 capacity);
}

/* A string that is a member of a class. */
struct MemberString {
    char *letters;
    ~MemberString() { endString((String *)this); }
};

/* A message of the test: it draws all texts at its place. */
struct FontTestMessage {
    s32 frame;                      /* 0x00 */
    s32 state;                      /* 0x04 */
    bool isDone;                    /* 0x08: it is deleted */
    f32 size;                       /* 0x0C: of a letter, in pixels */
    f32 x, y;                       /* 0x10 */
    s32 opacity;                    /* 0x18: rises to 128 */
    MemberString text;              /* 0x1C */

    static void operator delete(void *memory) { _ZdlPv(memory); }
};                                  /* 0x20 */

/* A place in a vector of the library. */
template <class T> struct VectorPlace {
    T *place;

    VectorPlace() : place(0) {}
    explicit VectorPlace(T *const &place) : place(place) {}
    T &operator*() const { return *place; }
    VectorPlace &operator++() { ++place; return *this; }
    VectorPlace operator++(int) { return VectorPlace(place++); }
    VectorPlace operator+(s32 count) const { return VectorPlace(place + count); }
    T *const &base() const { return place; }
};
template <class T> inline bool operator!=(const VectorPlace<T> &a, const VectorPlace<T> &b) { return a.base() != b.base(); }
template <class T> inline s32 operator-(const VectorPlace<T> &a, const VectorPlace<T> &b) { return a.base() - b.base(); }

/* std::vector. */
template <class T> struct Vector {
    typedef VectorPlace<T> iterator;

    T *first, *last, *limit;

    static void *operator new(u32 size) { return _Znwj(size); }
    iterator begin() { return iterator(first); }
    iterator end() { return iterator(last); }
    u32 size() const { return last - first; }
};

/* A vector with its constructor in place. The allocator has no data, but its type decides about the place on the stack. */
template <class T> struct VectorAllocator {
    VectorAllocator() throw() {}
    VectorAllocator(const VectorAllocator &) throw() {}
    ~VectorAllocator() throw() {}
};
template <class T> struct VectorBase : Vector<T> {
    VectorBase(const VectorAllocator<T> &) { first = 0; last = 0; limit = 0; }
};
template <class T> struct EmptyVector : VectorBase<T> {
    explicit EmptyVector(const VectorAllocator<T> &allocator = VectorAllocator<T>()) : VectorBase<T>(allocator) {}
};

struct FontTest {
    Vector<FontTestMessage *> *messages;    /* 0x00 */
    s32 frame;                              /* 0x04 */
    s32 unknown_08;
};                                          /* 0x0C */

extern "C" {
void FontTest_construct(FontTest *);
void FontTest_destruct(FontTest *);
void FontTest_update(FontTest *);
void FontTest_drawMessages(FontTest *);     /* no callers */
}

#endif
