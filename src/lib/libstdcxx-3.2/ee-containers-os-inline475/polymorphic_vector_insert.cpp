/* matching device: -fno-exceptions -fforce-addr -finline-limit=475 */
#include "polymorphic_vector_records.h"

extern "C" char D_006EDCE8[];
extern "C" char D_006EDCF8[];
template<> inline Record0051A980* RecordAllocator<Record0051A980>::allocate(std::size_t count)
{
    return static_cast<Record0051A980*>(MemoryManager_allocate(count * sizeof(Record0051A980), D_006EDCE8, D_006EDCF8));
}

extern "C" char D_006EDD40[];
template<> inline Record0051AC10* RecordAllocator<Record0051AC10>::allocate(std::size_t count)
{
    return static_cast<Record0051AC10*>(MemoryManager_allocate(count * sizeof(Record0051AC10), D_006EDCE8, D_006EDD40));
}

extern "C" char D_006EDD90[];
template<> inline Record0051AEA0* RecordAllocator<Record0051AEA0>::allocate(std::size_t count)
{
    return static_cast<Record0051AEA0*>(MemoryManager_allocate(count * sizeof(Record0051AEA0), D_006EDCE8, D_006EDD90));
}

namespace std {
typedef vector<Record0051A980, RecordAllocator<Record0051A980> > Vector0051A980;
extern template void Vector0051A980::_M_insert_aux(iterator, const Record0051A980&);

typedef vector<Record0051AC10, RecordAllocator<Record0051AC10> > Vector0051AC10;
extern template void Vector0051AC10::_M_insert_aux(iterator, const Record0051AC10&);

typedef vector<Record0051AEA0, RecordAllocator<Record0051AEA0> > Vector0051AEA0;
extern template void Vector0051AEA0::_M_insert_aux(iterator, const Record0051AEA0&);

template Record0051AEA0* __uninitialized_copy_aux(
    Record0051AEA0*, Record0051AEA0*, Record0051AEA0*, __false_type);
}
