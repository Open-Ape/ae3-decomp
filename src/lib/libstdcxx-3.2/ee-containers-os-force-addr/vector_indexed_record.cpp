/* matching device: -fno-exceptions -fforce-addr */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>

struct Record0050919C {
    std::vector<int> values;
    void* resource;
    float position;
    int index;
};

namespace std {
typedef allocator<int> ValueAllocator;
typedef _Vector_base<int, ValueAllocator> ValueBase;
typedef vector<Record0050919C> RecordVector;

template<> ValueBase::_Vector_base(size_t, const ValueAllocator&);
template<> ValueAllocator::~allocator() throw();
template<> ValueBase::~_Vector_base();
template<> vector<int>& vector<int>::operator=(const vector<int>&);

template<> Record0050919C* __copy_backward(
    Record0050919C*, Record0050919C*, Record0050919C*, random_access_iterator_tag);
template<> void _Destroy(Record0050919C*);

template RecordVector::iterator __uninitialized_copy_aux(
    RecordVector::iterator, RecordVector::iterator, RecordVector::iterator, __false_type);
extern template void RecordVector::_M_insert_aux(iterator, const Record0050919C&);
template void RecordVector::push_back(const Record0050919C&);
}
