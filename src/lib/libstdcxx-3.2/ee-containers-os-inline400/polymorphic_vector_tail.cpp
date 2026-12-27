/* matching device: -fno-exceptions -fforce-addr -finline-limit=400 */
#include "polymorphic_vector_records.h"

extern "C" char D_006EDCE8[], D_006EDDD8[], D_006EDE28[];

template<> inline Record0051B10C* RecordAllocator<Record0051B10C>::allocate(std::size_t count)
{
    return static_cast<Record0051B10C*>(MemoryManager_allocate(count * sizeof(Record0051B10C), D_006EDCE8, D_006EDDD8));
}

template<> inline Record0051B398* RecordAllocator<Record0051B398>::allocate(std::size_t count)
{
    return static_cast<Record0051B398*>(MemoryManager_allocate(count * sizeof(Record0051B398), D_006EDCE8, D_006EDE28));
}

namespace std {
typedef vector<Record0051B10C, RecordAllocator<Record0051B10C> > Vector0051B10C;
template void Vector0051B10C::_M_insert_aux(iterator, const Record0051B10C&);
template Vector0051B10C::iterator __uninitialized_copy_aux(
    Vector0051B10C::iterator, Vector0051B10C::iterator, Vector0051B10C::iterator, __false_type);

typedef vector<Record0051B398, RecordAllocator<Record0051B398> > Vector0051B398;
template void Vector0051B398::_M_insert_aux(iterator, const Record0051B398&);
template Vector0051B398::iterator __uninitialized_copy_aux(
    Vector0051B398::iterator, Vector0051B398::iterator, Vector0051B398::iterator, __false_type);
}
