// LetterSpriteLists_draw: for every std::list in the std::vector at +4, walks its nodes and calls
// FontCache_drawLetter(textSystem_getFontCache(), data, i) (i = vector index). An unused local std::vector<void *> is built and
// destroyed around the loops (GCC 3.2 libstdc++ shapes, placeholder names). The default allocator() argument of the
// vector constructor is a temporary with a destructor: it keeps the 16-byte slot at sp+0x10 that retail leaves unused.
// The loop exit is a return inside for(;;), so the destructor and epilogue sit right after the size test as in retail.
#include "common.h"

extern "C" {
s32 textSystem_getFontCache(void) throw();
void FontCache_drawLetter(s32 a, s32 b, u32 c) throw();
#ifdef VERSION_SCPS_15096
void LetterSpriteLists_free(void *p, unsigned int n) throw();
#else
void LetterSpriteVector_free(void *p, unsigned int n) throw();
#endif
}

template <typename T>
struct __normal_iterator {
    T *_M_current;
    explicit __normal_iterator(T *const &__i) : _M_current(__i) {}
    T *const &base() const { return _M_current; }
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    T &operator*() const { return *_M_current; }
};

template <typename T>
inline int operator-(const __normal_iterator<T> &a, const __normal_iterator<T> &b) { return a.base() - b.base(); }

struct _List_node_base {
    _List_node_base *_M_next;
    _List_node_base *_M_prev;
};

struct _List_node : _List_node_base {
    s32 _M_data;
};

struct _List_iterator_base {
    _List_node_base *_M_node;
    _List_iterator_base(_List_node_base *__x) : _M_node(__x) {}
    _List_iterator_base() {}
    void _M_incr() { _M_node = _M_node->_M_next; }
    bool operator==(const _List_iterator_base &__x) const { return _M_node == __x._M_node; }
    bool operator!=(const _List_iterator_base &__x) const { return _M_node != __x._M_node; }
};

template <typename _Tp, typename _Ref, typename _Ptr>
struct _List_iterator : _List_iterator_base {
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    typedef _List_iterator<_Tp, _Ref, _Ptr> _Self;
    _List_iterator(_List_node *__x) : _List_iterator_base(__x) {}
    _List_iterator() {}
    _List_iterator(const iterator &__x) : _List_iterator_base(__x._M_node) {}
    _Ref operator*() const { return ((_List_node *)_M_node)->_M_data; }
    _Self &operator++() { this->_M_incr(); return *this; }
};

struct List {
    typedef _List_iterator<s32, s32 &, s32 *> iterator;
    _List_node *_M_node;
    iterator begin() { return (_List_node *)_M_node->_M_next; }
    iterator end() { return _M_node; }
};

struct allocator {
    allocator() throw() {}
    allocator(const allocator &) throw() {}
    ~allocator() throw() {}
};

template <typename T>
struct Vector {
    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;
    typedef __normal_iterator<T> iterator;
    explicit Vector(const allocator &__a = allocator()) : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
#ifdef VERSION_SCPS_15096
    ~Vector() { LetterSpriteLists_free(_M_start, _M_end_of_storage - _M_start); }
#else
    ~Vector() { LetterSpriteVector_free(_M_start, _M_end_of_storage - _M_start); }
#endif
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    u32 size() { return u32(end() - begin()); }
    T &operator[](u32 __n) { return *(begin() + __n); }
};

struct Obj {
    s32 f0;
#ifdef VERSION_SCPS_15096
    Vector<Vector<s32> *> lists;
#else
    Vector<List *> lists;
#endif
};

#ifdef VERSION_SCPS_15096
/* Draws all collected letters of a font, page after page, which probably saves unpacking a page twice. */
extern "C" void LetterSpriteLists_draw(Obj *o)
{
    Vector<s32> tmp;
    for (u32 i = 0;; i++) {
        if (!(i < o->lists.size())) return;
        Vector<s32> *v = o->lists[i];
        s32 *it = 0;
        /* matching device: keep the iterator on the stack across calls. */
        asm("" : : "m"(it));
        s32 *current;
        for (it = v->_M_start; ({
            /* matching device: separate the updated pointer from the comparison copy. */
            register s32 *next asm("t7") = it;
            asm("" : "+r"(next) : "m"(it) : "memory");
            current = next;
            /* matching device: compare the copied pointer after updating the iterator. */
            asm("" : "+r"(current) : : "memory");
            current != v->_M_finish;
        }); ++it) {
            s32 d = *current;
            FontCache_drawLetter(textSystem_getFontCache(), d, i);
            /* matching device: reload the iterator after the callback. */
            asm("" : "+m"(it));
        }
    }
}
#else
/* Draws all collected letters of a font, page after page, which probably saves unpacking a page twice. */
extern "C" void LetterSpriteLists_draw(Obj *o)
{
    Vector<void *> tmp;
    for (u32 i = 0;; i++) {
        if (!(i < o->lists.size())) return;
        List *l = o->lists[i];
        for (List::iterator it = l->begin(); it != l->end(); ++it) {
            s32 d = *it;
            FontCache_drawLetter(textSystem_getFontCache(), d, i);
        }
    }
}
#endif
