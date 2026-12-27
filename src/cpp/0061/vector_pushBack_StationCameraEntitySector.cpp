// std_vector_SceneryModel_pushBack: std::vector<T*>::push_back(const T&) (GCC 3.2 libstdc++ shape)
typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};

typedef void *_Tp;
typedef __normal_iterator<_Tp *> iterator;

struct vector;
extern "C" void std_vector_SceneryModel_insertAux(vector *v, iterator __position, const _Tp &__x);

struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
};
extern "C" void vector_insert_StationCameraEntitySector(vector *v, iterator __position, const _Tp &__x);


extern "C" void vector_pushBack_StationCameraEntitySector(vector *v, const _Tp &__x) {
    if (v->_M_finish != v->_M_end_of_storage) {
        new (v->_M_finish) _Tp(__x);
        ++v->_M_finish;
    } else
        vector_insert_StationCameraEntitySector(v, v->end(), __x);
}
