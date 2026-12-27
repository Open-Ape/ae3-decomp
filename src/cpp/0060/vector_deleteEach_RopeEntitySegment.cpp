// std::for_each(first, last, DeleteObject()) over a vector<T *> (GCC 3.2 libstdc++ shape), placeholder names.
// T has no destructor: deleting it is a plain operator delete.
struct T {
    int unk0;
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

extern "C" DeleteObject vector_deleteEach_RopeEntitySegment(Iter first, Iter last, DeleteObject f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}
