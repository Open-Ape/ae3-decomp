// func_001DEDB8: looks an entry up by id in its bucket list (vector::at(id % 100)); refreshes its time or creates it.
#include "common.h"

extern "C" char D_006DB490[];
extern "C" void func_004159F8(const char *) throw();
extern "C" s32 func_004C5D6C(void *p, s32 n) throw();

struct _List_node_base {
    _List_node_base *_M_next;
    _List_node_base *_M_prev;
};
template <class _Tp>
struct _List_node : _List_node_base {
    _Tp _M_data;
};
struct _List_iterator_base {
    _List_node_base *_M_node;
    _List_iterator_base(_List_node_base *__x) : _M_node(__x) {}
    _List_iterator_base() {}
    void _M_incr() { _M_node = _M_node->_M_next; }
    bool operator==(const _List_iterator_base &__x) const { return _M_node == __x._M_node; }
    bool operator!=(const _List_iterator_base &__x) const { return _M_node != __x._M_node; }
};
template <class _Tp, class _Ref, class _Ptr>
struct _List_iterator : _List_iterator_base {
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    typedef _List_iterator<_Tp, _Ref, _Ptr> _Self;
    typedef _List_node<_Tp> _Node;
    _List_iterator(_Node *__x) : _List_iterator_base(__x) {}
    _List_iterator() {}
    _List_iterator(const iterator &__x) : _List_iterator_base(__x._M_node) {}
    _Ref operator*() const { return ((_Node *)_M_node)->_M_data; }
    _Self &operator++() { this->_M_incr(); return *this; }
    _Self operator++(int) { _Self __tmp = *this; this->_M_incr(); return __tmp; }
};
template <class _Tp>
struct list {
    typedef _List_node<_Tp> _Node;
    typedef _List_iterator<_Tp, _Tp &, _Tp *> iterator;
    _Node *_M_node;
    iterator begin() { return (_Node *)(_M_node->_M_next); }
    iterator end() { return _M_node; }
    void _M_put_node(_Node *__p) { func_004C5D6C(__p, 1); }
    iterator erase(iterator __position)
    {
        _List_node_base *__next_node = __position._M_node->_M_next;
        _List_node_base *__prev_node = __position._M_node->_M_prev;
        _Node *__n = (_Node *)__position._M_node;
        __prev_node->_M_next = __next_node;
        __next_node->_M_prev = __prev_node;
        _M_put_node(__n);
        return iterator((_Node *)__next_node);
    }
};

template <class _Tp>
struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    u32 size() const { return _M_finish - _M_start; }
    void _M_range_check(u32 __n) const
    {
        if (__n >= size())
            func_004159F8(D_006DB490);
    }
    _Tp &at(u32 __n) { _M_range_check(__n); return _M_start[__n]; }
};

// The sheet class of tile_cache_insert.cpp and func_001EB964.cpp.
struct Sheet {
    u8 pad0[0x1C];
#ifndef VERSION_SCPS_15096
    s32 f1C; // not in the Japanese version: what follows is 4 bytes lower there
#endif
    s32 id;  // 0x20: serial number, set by func_001EB964
};

struct Entry {
    s32 time;   // frame the entry was set
    u8 active;
    u8 pad5;
    u16 id;     // bucket = id % 100
    Sheet *sheet;
};

// The 16x16 grid starts at +8 with a 0x14 stride; it is addressed from the object base, as a slot whose Entry
// sits at +8 (the first slot's leading 8 bytes are frame/pad4).
struct Cell {
    s32 hdr[2];
    Entry e;
};

struct Grid {
    s32 frame;
    s32 pad4;
    u8 cells[0x1400];
    u8 pad1408[0x18];
    vector<list<Entry *> *> buckets;
};

struct Key {
    s32 pad0;
    u32 id;
    Sheet *sheet;
};

extern "C" Entry *func_001DEAF0(Grid *g, Key *k, s32 a2);

extern "C" Entry *func_001DEDB8(Grid *self, Key *k, s32 a2)
{
    u32 id = k->id;
    list<Entry *> *l = self->buckets.at(id % 100);
    for (list<Entry *>::iterator it = l->begin(); it != l->end(); it++) {
        Entry *e = *it;
#ifdef VERSION_SCPS_15096
        if (e->id == id && k->sheet->id == e->sheet->id) {
            e->time = self->frame;
            return e;
        }
#else
        if (e->id == id) {
            e->time = self->frame;
            return e;
        }
#endif
    }
    Entry *e = func_001DEAF0(self, k, a2);
    e->time = self->frame;
    return e;
}
