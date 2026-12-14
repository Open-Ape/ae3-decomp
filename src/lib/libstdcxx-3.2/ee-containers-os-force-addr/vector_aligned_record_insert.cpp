/* matching device: -fno-exceptions -fforce-addr */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>
#include "aligned_vector_records.h"

namespace std {
typedef vector<Record004EF428> Vector004EF428;
template<> Vector004EF428::iterator __uninitialized_copy_aux(
    Vector004EF428::iterator, Vector004EF428::iterator, Vector004EF428::iterator, __false_type);
template void Vector004EF428::_M_insert_aux(iterator, const Record004EF428&);

typedef vector<Record00514CC8> Vector00514CC8;
template<> Record00514CC8* __copy_backward(
    Record00514CC8*, Record00514CC8*, Record00514CC8*, random_access_iterator_tag);
extern template Vector00514CC8::iterator __uninitialized_copy_aux(
    Vector00514CC8::iterator, Vector00514CC8::iterator, Vector00514CC8::iterator, __false_type);
extern template void Vector00514CC8::_M_insert_aux(iterator, const Record00514CC8&);

typedef vector<Record00514D28> Vector00514D28;
template<> Record00514D28* __copy_backward(
    Record00514D28*, Record00514D28*, Record00514D28*, random_access_iterator_tag);
extern template Vector00514D28::iterator __uninitialized_copy_aux(
    Vector00514D28::iterator, Vector00514D28::iterator, Vector00514D28::iterator, __false_type);
extern template void Vector00514D28::_M_insert_aux(iterator, const Record00514D28&);

typedef vector<Record00514D88> Vector00514D88;
template<> Record00514D88* __copy_backward(
    Record00514D88*, Record00514D88*, Record00514D88*, random_access_iterator_tag);
template<> Vector00514D88::iterator __uninitialized_copy_aux(
    Vector00514D88::iterator, Vector00514D88::iterator, Vector00514D88::iterator, __false_type);
template void Vector00514D88::_M_insert_aux(iterator, const Record00514D88&);

typedef vector<Record00514DF4> Vector00514DF4;
template<> Record00514DF4* __copy_backward(
    Record00514DF4*, Record00514DF4*, Record00514DF4*, random_access_iterator_tag);
extern template Vector00514DF4::iterator __uninitialized_copy_aux(
    Vector00514DF4::iterator, Vector00514DF4::iterator, Vector00514DF4::iterator, __false_type);
template void Vector00514DF4::_M_insert_aux(iterator, const Record00514DF4&);

typedef vector<Record00517168> Vector00517168;
extern template Vector00517168::iterator __uninitialized_copy_aux(
    Vector00517168::iterator, Vector00517168::iterator, Vector00517168::iterator, __false_type);
template void Vector00517168::_M_insert_aux(iterator, const Record00517168&);

template void Vector00514CC8::push_back(const Record00514CC8&);
template void Vector00514D28::push_back(const Record00514D28&);
template void Vector00514D88::push_back(const Record00514D88&);
template void Vector00514DF4::push_back(const Record00514DF4&);
template void Vector00517168::push_back(const Record00517168&);
}
