/* Finds the entry whose key matches the source name, appending a new empty entry when there is none, and passes
   it on with the source. The entries are a std::vector (GCC 3.2 libstdc++ shape) of a key and an item list. */
#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct Item;

struct ItemListBase {
    Item *_M_start;
    Item *_M_finish;
    Item *_M_end_of_storage;
    ItemListBase() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    ~ItemListBase();
};

extern "C" {
void func_004ED104(Item *first, Item *last, s32 tag) throw();
void func_004ED0B4(ItemListBase *base) throw();
}

inline ItemListBase::~ItemListBase() { func_004ED0B4(this); }

struct ItemList : ItemListBase {
    ~ItemList() { func_004ED104(_M_start, _M_finish, 0); }
};

struct Entry {
    s32 key;
    ItemList list;
    Entry(s32 k) : key(k) {}
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<Entry *> iterator;

struct EntryVector;

extern "C" {
void func_004ECEBC(Entry *dst, const Entry *src) throw();
void func_004EC388(EntryVector *v, iterator pos, const Entry &x) throw();
}


struct EntryVector {
    Entry *_M_start;
    Entry *_M_finish;
    Entry *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
    size_t size() const { return _M_finish - _M_start; }
    void push_back(const Entry &x)
    {
        if (_M_finish != _M_end_of_storage) {
            Entry *p = _M_finish;
            if (p != 0)
                func_004ECEBC(p, &x);
            ++_M_finish;
        } else
            func_004EC388(this, end(), x);
    }
};

struct Source {
    u8 pad[0x10];
    u8 name[0x10];
};

extern "C" {
s32 func_0022827C(void *name) throw();
void func_00228BA0(Entry *e, Source *src, s32 arg) throw();
void func_00228DC4(EntryVector *v, Source *src, s32 arg);
}

void func_00228DC4(EntryVector *v, Source *src, s32 arg)
{
    s32 key = func_0022827C(src->name);
    size_t i = 0;
    Entry *found;

loop:
    if (i < v->size())
        goto check;
    {
        Entry e(key);
        /* matching device: unused local array, reserves the retail 16-byte stack area */
        s32 spare[2];
        v->push_back(e);
    }
    func_00228BA0(v->_M_finish - 1, src, arg);
    return;

check:
    found = &v->_M_start[i];
    if (found->key == key) {
        func_00228BA0(found, src, arg);
        return;
    }
    i++;
    goto loop;
}
