#include <vector>

// The loop used by the insertion path moves eight-byte elements. The functions for the same list that nothing in the library
// calls are in include/game/gadgets/weapons/traps.h (ShapeHits).
struct Record004FBDBC { unsigned words[2]; };

namespace std {
typedef vector<Record004FBDBC> RecordVector;
template<> void RecordVector::_M_insert_aux(iterator, const Record004FBDBC&)
    __asm__("ShapeHits_insert");

template Record004FBDBC* __copy_backward(Record004FBDBC*, Record004FBDBC*, Record004FBDBC*, random_access_iterator_tag);
}
