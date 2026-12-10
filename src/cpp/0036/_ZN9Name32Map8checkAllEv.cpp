// Name32Map::checkAll() (0x0036D94C; names are guesses): runs a check on every Name32Map's hash table, which the
// maps keep in a std::vector (D_00698220). The call goes to the game's std::for_each<..., CheckTable> copy
// (0x005B9A50); written with a minimal std::vector so the call is not a tail call, as in retail.
#include "common.h"

namespace __gnu_cxx {
template <typename _Iterator, typename _Container> class __normal_iterator {
protected:
    _Iterator _M_current;

public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};
}
namespace std {
template <typename _Tp> class allocator {};
template <typename _Tp, typename _Alloc = allocator<_Tp> > class vector {
public:
    typedef __gnu_cxx::__normal_iterator<_Tp *, vector> iterator;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
};
template <typename _InputIter, typename _Function> _Function for_each(_InputIter __first, _InputIter __last, _Function __f);
}

struct Name32;
template <class K> class HashTable;
extern std::vector<HashTable<Name32> *> D_00698220;

struct CheckTable {
    void operator()(HashTable<Name32> *table) const;
};

class Name32Map {
public:
    static void checkAll();
};

void Name32Map::checkAll()
{
    std::for_each(D_00698220.begin(), D_00698220.end(), CheckTable());
}
