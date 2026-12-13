#include <locale>

namespace std {
template moneypunct<char, false>::~moneypunct();
template moneypunct<char, true>::~moneypunct();
template numpunct<char>::~numpunct();
template __timepunct<char>::~__timepunct();
template messages<char>::~messages();
template collate<char>::~collate();
}
