/* matching device: -fno-exceptions -fforce-addr */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>

#include "aligned_vector_records.h"

struct Record00519F94 { unsigned lanes[4]; } __attribute__((aligned(16)));
struct Entry0051A050;

namespace std {
typedef vector<Record00517168> Vector00517168;
template<> template<> Record00517168* Vector00517168::_M_allocate_and_copy(
    size_type, Record00517168*, Record00517168*);
template<> void __destroy_aux(Record00517168*, Record00517168*, __false_type);
template<> void __simple_alloc<Record00517168, __malloc_alloc_template<0> >::deallocate(Record00517168*, size_t);
template void Vector00517168::reserve(size_type);

typedef vector<Record00519F94> RecordVector;
typedef vector<Entry0051A050*> PointerVector;

template<> template<> Record00519F94* RecordVector::_M_allocate_and_copy(
    size_type, Record00519F94*, Record00519F94*);
template<> void __destroy_aux(Record00519F94*, Record00519F94*, __false_type);
template void RecordVector::reserve(size_type);

template<> template<> Entry0051A050** PointerVector::_M_allocate_and_copy(
    size_type, Entry0051A050**, Entry0051A050**);
template void PointerVector::reserve(size_type);
}
