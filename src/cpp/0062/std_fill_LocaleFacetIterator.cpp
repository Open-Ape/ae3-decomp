template <class T> struct It {
    T *_M_current;
    It() : _M_current(0) {}
    explicit It(T *p) : _M_current(p) {}
    T &operator*() const { return *_M_current; }
    It &operator++() { ++_M_current; return *this; }
    T *const &base() const { return _M_current; }
};
template <class T> inline bool operator!=(const It<T> &a, const It<T> &b) { return a.base() != b.base(); }

/* Overwrites a range in the component list of a locale with one pointer, when entries are inserted without new memory. */
extern "C" void std_fill_LocaleFacetIterator(It<int> first, It<int> last, const int &val)
{
    for (; first != last; ++first) *first = val;
}
