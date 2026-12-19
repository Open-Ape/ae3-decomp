/* Finds the sub-entry of a group whose key matches the source name, appending a new empty one when there is none,
   and applies the parameters built from the source to it. The sub-entries are a std::vector (GCC 3.2 libstdc++
   shape, push_back written out) of a key and an item list. */
#include "common.h"

typedef unsigned int size_t;

struct SubItem;

struct SubItemListBase {
    SubItem *_M_start;
    SubItem *_M_finish;
    SubItem *_M_end_of_storage;
    SubItemListBase() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    ~SubItemListBase();
};

extern "C" {
void func_004ED08C(SubItem *first, SubItem *last, s32 tag) throw();
void func_004ED01C(SubItemListBase *base) throw();
}

inline SubItemListBase::~SubItemListBase() { func_004ED01C(this); }

struct SubItemList : SubItemListBase {
    ~SubItemList() { func_004ED08C(_M_start, _M_finish, 0); }
};

struct Sub {
    s32 key;
    SubItemList list;
    Sub(s32 k) : key(k) {}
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
typedef __normal_iterator<Sub *> iterator;

struct SubVector;

extern "C" {
void func_004ECDB0(Sub *dst, const Sub *src) throw();
void func_004EC07C(SubVector *v, iterator pos, const Sub &x) throw();
}


struct SubVector {
    Sub *_M_start;
    Sub *_M_finish;
    Sub *_M_end_of_storage;
};

struct Group {
    s32 key;
    SubVector list;
};

struct Source {
    u8 pad[0x14];
    u8 name[0x10];
};

struct Params {
    u32 w[12];
};

extern "C" {
s32 func_0022827C(void *name) throw();
Params func_00228F24(Source *src, s32 arg) throw();
void func_00228588(Sub *sub, const Params &p) throw();
void func_00228BA0(Group *g, Source *src, s32 arg);
}

void func_00228BA0(Group *g, Source *src, s32 arg)
{
    s32 key = func_0022827C(src->name);
    size_t i = 0;
    Sub *found;

    goto loop;
check:
    found = &g->list._M_start[i];
    if (found->key == key) {
        func_00228588(found, func_00228F24(src, arg));
        return;
    }
    i++;
loop:
    if (i < (size_t)(g->list._M_finish - g->list._M_start))
        goto check;
    {
        SubVector *v = &g->list;
        Sub e(key);
        /* matching device: unused local array, reserves the retail 16-byte stack area */
        s32 spare[2];
        if (g->list._M_finish != g->list._M_end_of_storage) {
            Sub *q = g->list._M_finish;
            if (q != 0)
                func_004ECDB0(q, &e);
            g->list._M_finish++;
        } else
            func_004EC07C(v, iterator(g->list._M_finish), e);
    }
    {
        Sub *last = g->list._M_finish - 1;
        func_00228588(last, func_00228F24(src, arg));
    }
}
