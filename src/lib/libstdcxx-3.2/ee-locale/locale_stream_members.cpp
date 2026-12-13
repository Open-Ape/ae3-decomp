#include <limits>
#include <locale>

namespace std {
typedef istreambuf_iterator<char> input_iterator;
typedef ostreambuf_iterator<char> output_iterator;
template string moneypunct<char, false>::curr_symbol() const;
template string moneypunct<char, false>::grouping() const;
template string moneypunct<char, false>::negative_sign() const;
template string moneypunct<char, false>::positive_sign() const;
template string moneypunct<char, true>::curr_symbol() const;
template string moneypunct<char, true>::grouping() const;
template string moneypunct<char, true>::negative_sign() const;
template string moneypunct<char, true>::positive_sign() const;
template string numpunct<char>::grouping() const;
template string numpunct<char>::truename() const;
template string numpunct<char>::falsename() const;
template input_iterator money_get<char>::do_get(input_iterator, input_iterator, bool, ios_base&, ios_base::iostate&, string&) const;
template output_iterator money_put<char>::do_put(output_iterator, bool, ios_base&, char, const string&) const;
template input_iterator num_get<char>::do_get(input_iterator, input_iterator, ios_base&, ios_base::iostate&, bool&) const;
template output_iterator num_put<char>::do_put(output_iterator, ios_base&, char, bool) const;
template output_iterator num_put<char>::_M_widen_float(output_iterator, ios_base&, char, char*, int) const;
template void time_get<char>::_M_extract_num(input_iterator&, input_iterator&, int&, int, int, size_t, const ctype<char>&, ios_base::iostate&) const;
template void time_get<char>::_M_extract_name(input_iterator&, input_iterator&, int&, const char**, size_t, ios_base::iostate&) const;
template input_iterator time_get<char>::do_get_date(input_iterator, input_iterator, ios_base&, ios_base::iostate&, tm*) const;
template input_iterator time_get<char>::do_get_time(input_iterator, input_iterator, ios_base&, ios_base::iostate&, tm*) const;
template input_iterator time_get<char>::do_get_weekday(input_iterator, input_iterator, ios_base&, ios_base::iostate&, tm*) const;
template input_iterator time_get<char>::do_get_monthname(input_iterator, input_iterator, ios_base&, ios_base::iostate&, tm*) const;
template input_iterator time_get<char>::do_get_year(input_iterator, input_iterator, ios_base&, ios_base::iostate&, tm*) const;
template void time_get<char>::_M_extract_via_format(input_iterator&, input_iterator&, ios_base&, ios_base::iostate&, tm*, const char*) const;
template bool __verify_grouping(const string&, string&);
template char* __add_grouping(char*, char, const char*, const char*, const char*, const char*);
template input_iterator num_get<char>::_M_extract_float(input_iterator, input_iterator, ios_base&, ios_base::iostate&, string&) const;
template input_iterator num_get<char>::_M_extract_int(input_iterator, input_iterator, ios_base&, ios_base::iostate&, string&, int&) const;
}
