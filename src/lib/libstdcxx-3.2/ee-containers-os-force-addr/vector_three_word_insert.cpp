/* matching device: -fno-exceptions -fforce-addr */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>

struct Record004EB248 {
    unsigned first, second, third;
    Record004EB248(const Record004EB248& src)
        : first(src.first), second(src.second), third(src.third) {}
};

namespace std {
typedef vector<Record004EB248> RecordVector;
template<> RecordVector::iterator __uninitialized_copy_aux(
    RecordVector::iterator, RecordVector::iterator, RecordVector::iterator, __false_type);
template void RecordVector::_M_insert_aux(iterator, const Record004EB248&);
}
