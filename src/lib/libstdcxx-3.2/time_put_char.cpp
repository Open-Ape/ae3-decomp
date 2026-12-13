#include <locale>

namespace std {
template time_put<char>::iter_type time_put<char>::do_put(
    iter_type, ios_base&, char, const tm*, char, char) const;
}
