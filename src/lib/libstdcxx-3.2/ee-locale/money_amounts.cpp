#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <limits>
#include <locale>
namespace std {
typedef istreambuf_iterator<char> input_iterator;
typedef ostreambuf_iterator<char> output_iterator;
template string moneypunct<char, false>::grouping() const;
template input_iterator money_get<char>::do_get(input_iterator, input_iterator, bool, ios_base&, ios_base::iostate&, long double&) const;
template output_iterator money_put<char>::do_put(output_iterator, bool, ios_base&, char, long double) const;
}
