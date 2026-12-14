/* matching device: -fno-exceptions -fforce-addr */
#include "polymorphic_vector_records.h"

namespace std {
typedef vector<Record0051A980, RecordAllocator<Record0051A980> > Vector0051A980;
template Vector0051A980::iterator __uninitialized_copy_aux(
    Vector0051A980::iterator, Vector0051A980::iterator, Vector0051A980::iterator, __false_type);

typedef vector<Record0051AC10, RecordAllocator<Record0051AC10> > Vector0051AC10;
template Vector0051AC10::iterator __uninitialized_copy_aux(
    Vector0051AC10::iterator, Vector0051AC10::iterator, Vector0051AC10::iterator, __false_type);

typedef vector<Record0051AEA0, RecordAllocator<Record0051AEA0> > Vector0051AEA0;
template Vector0051AEA0::iterator __uninitialized_copy_aux(
    Vector0051AEA0::iterator, Vector0051AEA0::iterator, Vector0051AEA0::iterator, __false_type);
}
