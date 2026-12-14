/* matching device: -fno-exceptions -fforce-addr */
#include "allocator_vector_records.h"

namespace std {
typedef Record00510FE0 R;
typedef AllocatorRecordVector V;
template<> void V::reserve(size_type);
template<> R* __uninitialized_copy_aux(V::const_iterator, V::const_iterator, R*, __false_type);
template<> _Vector_base<R, RecordAllocator<R> >::_Vector_base(size_t, const RecordAllocator<R>&);
}

#include "allocator_vector_group.h"

namespace std {
typedef AllocatorGroupVector Groups;
template Groups::iterator __uninitialized_copy_aux(Groups::iterator, Groups::iterator, Groups::iterator, __false_type);
}
