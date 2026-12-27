/* std::uninitialized_copy of the library for ChxNode, with pointers: ChxNodeList_reserve calls it. */
typedef unsigned int size_t;
typedef unsigned long long u64;

inline void *operator new(size_t, void *p) throw() { return p; }

struct ChxNode {
    u64 d[18];
} __attribute__((aligned(16)));

extern "C" ChxNode *ChxNodeList_copyTo(ChxNode *first, ChxNode *last, ChxNode *result) {
    for (; first != last; ++first, ++result)
        new (result) ChxNode(*first);
    return result;
}
