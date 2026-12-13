// Explicit instantiations from the bundled GCC 3.2 libstdc++ headers.
#include <locale>
#include <sstream>
#include <string>

namespace std {
template basic_string<char>::_Alloc_hider::_Alloc_hider(char*, const allocator<char>&);
template basic_string<char>::basic_string(size_type, char, const allocator<char>&);
template string& basic_string<char>::insert(size_type, const char*, size_type);
template char* basic_string<char>::_S_construct(size_type, char, const allocator<char>&);

template basic_streambuf<char>::~basic_streambuf();
template streambuf::int_type basic_streambuf<char>::sgetc();
template streambuf::int_type basic_streambuf<char>::sbumpc();
template streambuf::int_type basic_streambuf<char>::uflow();
template streambuf::pos_type basic_streambuf<char>::seekoff(off_type, ios_base::seekdir, ios_base::openmode);
template streambuf::pos_type basic_streambuf<char>::seekpos(pos_type, ios_base::openmode);
template stringbuf::int_type basic_stringbuf<char>::underflow();
template stringbuf::int_type basic_stringbuf<char>::pbackfail(int_type);

template num_put<char>::iter_type num_put<char>::_M_insert(iter_type, ios_base&, char, const char*, int) const;
template num_put<char>::iter_type num_put<char>::do_put(iter_type, ios_base&, char, const void*) const;
}
