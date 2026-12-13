// The retail facets call the shared string disposal function at 0x00626D48.
// Declare it before GCC 3.2 instantiates the string templates.
#include <bits/c++config.h>
#undef _GLIBCPP_NO_TEMPLATE_EXPORT
#include <string>

namespace std {
template<> void string::_Rep::_M_dispose(const allocator<char>&);
}

#define _GLIBCPP_NO_TEMPLATE_EXPORT 1
#include <locale>

namespace std {

template num_get<char>::iter_type num_get<char>::do_get(
    iter_type, iter_type, ios_base&, ios_base::iostate&, long&) const;
template num_get<char>::iter_type num_get<char>::do_get(
    iter_type, iter_type, ios_base&, ios_base::iostate&, unsigned short&) const;
template num_get<char>::iter_type num_get<char>::do_get(
    iter_type, iter_type, ios_base&, ios_base::iostate&, unsigned int&) const;
template num_get<char>::iter_type num_get<char>::do_get(
    iter_type, iter_type, ios_base&, ios_base::iostate&, unsigned long&) const;
template num_get<char>::iter_type num_get<char>::do_get(
    iter_type, iter_type, ios_base&, ios_base::iostate&, long long&) const;
template num_get<char>::iter_type num_get<char>::do_get(
    iter_type, iter_type, ios_base&, ios_base::iostate&, unsigned long long&) const;
template num_get<char>::iter_type num_get<char>::do_get(
    iter_type, iter_type, ios_base&, ios_base::iostate&, float&) const;
template num_get<char>::iter_type num_get<char>::do_get(
    iter_type, iter_type, ios_base&, ios_base::iostate&, double&) const;
template num_get<char>::iter_type num_get<char>::do_get(
    iter_type, iter_type, ios_base&, ios_base::iostate&, long double&) const;
template num_get<char>::iter_type num_get<char>::do_get(
    iter_type, iter_type, ios_base&, ios_base::iostate&, void*&) const;

template money_base::pattern moneypunct<char, false>::do_pos_format() const;
template money_base::pattern moneypunct<char, false>::do_neg_format() const;
template money_base::pattern moneypunct<char, true>::do_pos_format() const;
template money_base::pattern moneypunct<char, true>::do_neg_format() const;

template int collate<char>::do_compare(const char*, const char*, const char*, const char*) const;
template long collate<char>::do_hash(const char*, const char*) const;
}
