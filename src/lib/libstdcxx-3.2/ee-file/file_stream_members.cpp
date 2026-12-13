#include <fstream>
#include <sstream>

namespace std {
template class basic_streambuf<char>;
template class basic_stringbuf<char>;
template class basic_filebuf<char>;
template class basic_ostream<char>::sentry;
template ostream& basic_ostream<char>::put(char);
}
