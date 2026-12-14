#include <vector>

// The two copy loops used by the insertion path move eight-byte elements.
struct Record004FBDBC { unsigned words[2]; };

namespace std {
typedef vector<Record004FBDBC> RecordVector;
template<> void RecordVector::_M_insert_aux(iterator, const Record004FBDBC&)
    __asm__("func_004FBE1C");

template void RecordVector::push_back(const Record004FBDBC&);
template Record004FBDBC* __copy(Record004FBDBC*, Record004FBDBC*, Record004FBDBC*, random_access_iterator_tag);
template Record004FBDBC* __copy_backward(Record004FBDBC*, Record004FBDBC*, Record004FBDBC*, random_access_iterator_tag);
}
