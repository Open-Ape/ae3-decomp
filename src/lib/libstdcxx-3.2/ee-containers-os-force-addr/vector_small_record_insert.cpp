/* matching device: -fno-exceptions -fforce-addr */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>

struct Record004FBDBC { unsigned words[2]; };
struct Record00516338 { unsigned char bytes[4]; };

struct Record00522694 {
    float x, y;
    Record00522694(const Record00522694& src) : x(src.x), y(src.y) {}
};

namespace std {
typedef vector<Record004FBDBC> WordPairVector;
typedef vector<Record00516338> ByteRecordVector;

template<> Record004FBDBC* __copy_backward(
    Record004FBDBC*, Record004FBDBC*, Record004FBDBC*, random_access_iterator_tag);
template<> WordPairVector::iterator __uninitialized_copy_aux(
    WordPairVector::iterator, WordPairVector::iterator, WordPairVector::iterator, __false_type);

template Record00516338* __copy_backward(
    Record00516338*, Record00516338*, Record00516338*, random_access_iterator_tag);
extern template ByteRecordVector::iterator __uninitialized_copy_aux(
    ByteRecordVector::iterator, ByteRecordVector::iterator, ByteRecordVector::iterator, __false_type);

template void WordPairVector::_M_insert_aux(iterator, const Record004FBDBC&);
template void ByteRecordVector::_M_insert_aux(iterator, const Record00516338&);

template void ByteRecordVector::push_back(const Record00516338&);
template Record00516338* __copy(
    Record00516338*, Record00516338*, Record00516338*, random_access_iterator_tag);

typedef vector<Record00522694> FloatPairVector;
template<> void FloatPairVector::_M_insert_aux(iterator, const Record00522694&);
template void FloatPairVector::push_back(const Record00522694&);
}
