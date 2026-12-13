#include <fstream>
#include <sstream>

namespace std {
template basic_stringbuf<char>::~basic_stringbuf();
template streambuf* basic_stringbuf<char>::setbuf(char*, streamsize);
template streamsize basic_filebuf<char>::xsgetn(char*, streamsize);
}
