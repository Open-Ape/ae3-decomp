#include "common.h"

/* The shared string and its empty allocator. */
struct Alloc { Alloc() throw() {} ~Alloc() throw(); } __attribute__((aligned(16)));
struct Rep { s32 length, capacity, references; };
extern "C" {
void func_00626C70(Alloc *a) throw();
void func_00626D48(Rep *rep, const Alloc *a) throw();
void func_0049C148(void *s) throw();
void _ZdlPv(void *p) throw();
void *memmove(void *to, const void *from, u32 size) throw();
}
inline Alloc::~Alloc() throw() { func_00626C70(this); }
struct Holder { char *p; ~Holder() { func_0049C148(this); } };
struct String {
    Holder h;
    Rep *rep() const { return (Rep *)h.p - 1; }
    ~String() { func_00626D48(rep(), &(const Alloc &)Alloc()); }
};

/* Layouts inferred from the fields used here. */
struct Message {
    s32 frame;
    s32 state;
    bool done;
    f32 scale, x, y;
    s32 alpha;
    String text;
    void operator delete(void *p) { _ZdlPv(p); }
};
struct Line {
    u16 *text;
    u32 bytes;
    u32 size() const { return bytes >> 1; }
};

/* The parts of the standard vector and its iterator used here. */
template <class T> struct Iter {
    T *cur;
    Iter() : cur(0) {}
    explicit Iter(T *const &p) : cur(p) {}
    T &operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
    Iter operator++(int) { return Iter(cur++); }
    Iter operator+(s32 n) const { return Iter(cur + n); }
    T *const &base() const { return cur; }
};
template <class T> inline bool operator!=(const Iter<T> &a, const Iter<T> &b) { return a.base() != b.base(); }

template <class T> struct Vector {
    T *start, *finish, *limit;
    typedef Iter<T> iterator;
    iterator begin() { return iterator(start); }
    iterator end() { return iterator(finish); }
    iterator erase(iterator pos)
    {
        if (pos + 1 != end())
            memmove(pos.cur, (pos + 1).cur, (char *)finish - (char *)(pos + 1).cur);
        --finish;
        return pos;
    }
};
extern "C" {
extern Vector<Line *> D_00646540;
void func_004CFA74(Message *);
#ifdef VERSION_SCPS_15096
void *func_001E96BC(s32, String *);
#else
void *func_001E96BC(s32);
#endif
void func_001E2658(void *, f32, f32);
void func_001E26AC(void *, f32, f32);
void func_001E2664(void *, s32, s32, s32, s32, f32);
}
struct Board { Vector<Message *> *messages; };

/* Draws every message, then deletes the first finished one. */
extern "C" void func_001F1708(Board *self)
{
    Vector<Message *>::iterator it;
    for (it = self->messages->begin(); it != self->messages->end(); it++) {
        Message *m = *it;
        func_004CFA74(m);
        f32 y = m->y;
        for (Vector<Line *>::iterator line = D_00646540.begin(); line != D_00646540.end(); ++line) {
#ifdef VERSION_SCPS_15096
            u16 *text = (*line)->text;
            f32 scale = m->scale;
            f32 x = m->x;
            for (u32 i = 0; i < (*line)->size(); i++) {
#else
            /* matching device: the index is declared before the scale and position. */
            u32 i = 0;
            f32 scale = m->scale;
            f32 x = m->x;
            u16 *text = (*line)->text;
            for (; i < (*line)->size(); i++) {
#endif
#ifdef VERSION_SCPS_15096
                void *glyph = func_001E96BC(text[i], &m->text);
#else
                void *glyph = func_001E96BC(text[i]);
#endif
                func_001E2658(glyph, x, y);
                func_001E26AC(glyph, scale, scale);
                func_001E2664(glyph, 0x80, 0x80, 0x80, m->alpha, 1.0f);
                x += scale * 1.1f;
            }
            y += scale * 1.1f;
        }
    }
    for (it = self->messages->begin(); it != self->messages->end(); it++) {
        Message *m = *it;
        if (m->done) {
            self->messages->erase(it);
            delete m;
            break;
        }
    }
}
