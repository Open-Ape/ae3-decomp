// Reconstructed from retail iterator loop; virtual deleting destructor offset 4.
// std::for_each(first, last, DeleteObject()) over a vector<T *> (GCC 3.2 libstdc++ shape), placeholder names.
// The virtual method count reproduces the observed deleting-destructor slot.
struct T {
    virtual ~T();
};

struct Iter {
    T **cur;
    T *&operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.cur != b.cur; }

struct DeleteObject {
    void operator()(T *p) const { if (p) delete p; }
};



extern "C" DeleteObject EntityStates_deleteAll(Iter first, Iter last, DeleteObject f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}
