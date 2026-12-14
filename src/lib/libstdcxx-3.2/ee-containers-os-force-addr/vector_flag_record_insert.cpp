/* matching device: -fno-exceptions -fforce-addr */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>
#include "aligned_vector_records.h"
#include "matrix_pair_record.h"

struct Record005143DC {
    AlignedRecordHead head;
    unsigned first, second, third, fourth;
    bool flag;

    Record005143DC(const Record005143DC& src)
        : head(src.head), first(src.first), second(src.second), third(src.third),
          fourth(src.fourth), flag(src.flag) {}
};

namespace std {
typedef vector<Record005143DC> Vector005143DC;
typedef vector<Record0051B7FC> Vector0051B7FC;
template Vector005143DC::iterator __uninitialized_copy_aux(
    Vector005143DC::iterator, Vector005143DC::iterator, Vector005143DC::iterator, __false_type);
template Vector0051B7FC::iterator __uninitialized_copy_aux(
    Vector0051B7FC::iterator, Vector0051B7FC::iterator, Vector0051B7FC::iterator, __false_type);
template void Vector005143DC::_M_insert_aux(iterator, const Record005143DC&);
template void Vector0051B7FC::_M_insert_aux(iterator, const Record0051B7FC&);
}
