// std::for_each(deque<Item *>::iterator first, deque<Item *>::iterator last, Deleter f) (GCC 3.2 libstdc++ shape):
// deletes every Item of the range. deque_incrementIterator_SoundBdRequest = deque iterator operator++ (out of line),
// string_destruct = ~string (out of line), operator_delete = operator delete.
typedef unsigned int size_t;
extern "C" void operator_delete(void *p);
inline void operator delete(void *p) { operator_delete(p); }

struct String;
extern "C" void string_destruct(String *s) throw();
struct String {
    char *_M_p;
    ~String() { string_destruct(this); }
};

struct Item {
    String s0;
    String s4;
    int i8;
    String sC;
    String s10;
    int pad14[3];
    String s20;
};

struct iterator;
extern "C" iterator *deque_incrementIterator_SoundBdRequest(iterator *it);
struct iterator {
    Item **_M_cur;
    Item **_M_first;
    Item **_M_last;
    Item ***_M_node;
    iterator(const iterator &x) : _M_cur(x._M_cur), _M_first(x._M_first), _M_last(x._M_last), _M_node(x._M_node) {}
    Item *&operator*() const { return *_M_cur; }
    iterator &operator++() { return *deque_incrementIterator_SoundBdRequest(this); }
};
inline bool operator!=(const iterator &a, const iterator &b) { return a._M_cur != b._M_cur; }

struct Deleter {
    void operator()(Item *p) { delete p; }
};

extern "C" Deleter deque_deleteAll_SoundBdRequest(iterator __first, iterator __last, Deleter __f) {
    for (; __first != __last; ++__first)
        __f(*__first);
    return __f;
}
