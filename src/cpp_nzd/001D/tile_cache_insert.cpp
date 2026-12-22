// func_001DEAF0: takes a free tile entry, stores its id and sheet, and adds it to the list of its bucket
// (buckets.at(id % 100)). Then it draws the sheet's tile into the 512-wide pixel buffer (0 where the mask bit is set,
// 7 elsewhere) and marks the area as changed. Names and types are inferred.
#include "common.h"
typedef unsigned int size_t;

extern "C" {
void *func_0044E420(size_t) throw();
extern char D_006DB490[];
void func_004159F8(const char *) throw();
}

inline void *operator new(size_t, void *p) throw() { return p; }

template <class T1, class T2>
inline void _Construct(T1 *p, const T2 &value) { new ((void *)p) T1(value); }

struct _List_node_base {
    _List_node_base *_M_next;
    _List_node_base *_M_prev;
};

template <class T>
struct _List_node : public _List_node_base {
    T _M_data;
};

template <class T>
struct _List_iterator {
    _List_node_base *_M_node;
    _List_iterator(_List_node_base *x) : _M_node(x) {}
    _List_iterator(const _List_iterator &x) : _M_node(x._M_node) {}
};

template <class T>
struct list {
    _List_node<T> *_M_node;
    _List_node<T> *_M_get_node() {
        return (_List_node<T> *)func_0044E420(sizeof(_List_node<T>));
    }
    _List_node<T> *_M_create_node(const T &x) {
        _List_node<T> *p = _M_get_node();
        _Construct(&p->_M_data, x);
        return p;
    }
    _List_iterator<T> end() { return _List_iterator<T>(_M_node); }
    _List_iterator<T> insert(_List_iterator<T> pos, const T &x) {
        _List_node<T> *tmp = _M_create_node(x);
        tmp->_M_next = pos._M_node;
        tmp->_M_prev = pos._M_node->_M_prev;
        pos._M_node->_M_prev->_M_next = tmp;
        pos._M_node->_M_prev = tmp;
        return tmp;
    }
    void push_back(const T &x) { insert(end(), x); }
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

struct Shape {
    u8 pad0[0x30];
    s32 w;      // 0x30
    s32 h;      // 0x34
    u8 pad38[8];
    s32 stride; // 0x40
};

// The class of the fonts in src/cpp/001E/func_001EB964.cpp.
struct Sheet {
    u8 pad0[8];
    s32 cols;     // 0x8
    u8 padC[0x1C - 0xC];
#ifndef VERSION_SCPS_15096
    s32 f1C;      // not in the Japanese version: what follows is 4 bytes lower there
#endif
    s32 id;       // 0x20: serial number
    u8 pad24[4];
    Shape *shape; // 0x28
};

struct Desc {
    s32 pad0;
    u32 id;      // 0x4
    Sheet *sheet; // 0x8
    s32 index;   // 0xC
};

struct Entry {
    s32 pad0;
    u16 pad4;
    u16 id;      // 0x6
    Sheet *sheet; // 0x8
    s32 x;       // 0xC
    s32 y;       // 0x10
};

struct Grid {
    s32 frame;
    s32 pad4;
    u8 cells[0x1400];
    u8 pad1408[0x14];
    s32 f141C;
    vector<list<Entry *> *> buckets;
};

extern "C" {
/* matching device: no argument is set for this call, although the matched definition takes the grid. */
Entry *func_001DE9D4(void *) throw();
/* matching device: the first result is passed on as a plain word and the second is used as a byte pointer. */
s32 func_0028A31C(void) throw();
u8 *func_0028A4B0(s32, s32) throw();
s32 func_001E96DC(void) throw();
/* matching device: these calls pass the values seen here; the matched definitions use other types or fewer arguments. */
s32 func_001DF3A0(s32, Sheet *, s32) throw();
u16 *func_001DEA4C(Grid *) throw();
s32 func_001DEA58(Grid *g, s32 x, s32 y) throw();
s32 func_001DEAE8(u8 *buf, s32 x, s32 y, s32 w, s32 h) throw();
}

static inline bool TestBit(u16 *mask, s32 i) { u16 *word = mask + (i >> 4); return ((u32)*word >> (i & 0xF)) & 1; }

extern "C" Entry *func_001DEAF0(Grid *self, Desc *desc, s32 arg)
{
    /* matching device: the reference keeps the pointer in a stack temporary, where push_back takes its address. */
    Entry *const &entry = func_001DE9D4(self);
    u8 *pixels = func_0028A4B0(func_0028A31C(), self->f141C);
    u32 bucket = desc->id % 100;
    entry->id = desc->id;
    entry->sheet = desc->sheet;
    self->buckets.at(bucket)->push_back(entry);
    func_001DF3A0(func_001E96DC(), desc->sheet, arg);

    u16 *mask = func_001DEA4C(self);
    Sheet *sheet = desc->sheet;
    s32 x0 = (desc->index % sheet->cols) * sheet->shape->w;
    s32 y0 = (desc->index / sheet->cols) * sheet->shape->h;
    s32 row = entry->y << 5;
    s32 left = entry->x << 5;
    s32 top = row;
    func_001DEA58(self, entry->x, entry->y);

    s32 y;
    for (y = y0; y < y0 + sheet->shape->h; y++, row++) {
        Shape *shape;
        s32 col = left;
        // The bounds and the stride read the same shape pointer.
        for (s32 x = x0; x < x0 + (shape = sheet->shape)->w; x++, col++) {
            s32 at = col + (row << 9);
            if (TestBit(mask, shape->stride * y + x))
                pixels[at] = 0;
            else
                pixels[at] = 7;
        }
    }
    // The first loop already ends at this limit, so this pass never runs.
    for (; y < y0 + sheet->shape->h; y++) {
        s32 col = left;
        for (s32 x = x0; x < x0 + sheet->shape->w; x++, col++)
            pixels[col + (row << 9)] = 0;
    }
    func_001DEAE8(pixels, left, top, sheet->shape->w, sheet->shape->h);
    return entry;
}
