/* matching device: -fno-exceptions */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>

// Retail vector elements have 44 bytes and four-byte alignment.
struct Record004ED480 { unsigned words[11]; };

namespace std {
typedef vector<Record004ED480> RecordVector;
template void RecordVector::_M_insert_aux(iterator, const Record004ED480&);
template RecordVector::iterator __uninitialized_copy_aux(
    RecordVector::iterator, RecordVector::iterator, RecordVector::iterator, __false_type);
template Record004ED480* __uninitialized_copy_aux(
    RecordVector::const_iterator, RecordVector::const_iterator, Record004ED480*, __false_type);
}
