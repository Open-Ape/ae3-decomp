/* matching device: -fno-exceptions -fforce-addr */
#include "polymorphic_vector_records.h"

namespace std {
typedef vector<Record0051A980, RecordAllocator<Record0051A980> > Vector0051A980;
template<> template<> Record0051A980* Vector0051A980::_M_allocate_and_copy(
    size_type, Record0051A980*, Record0051A980*);
template<> void __destroy_aux(Record0051A980*, Record0051A980*, __false_type);
template void Vector0051A980::reserve(size_type);
}
