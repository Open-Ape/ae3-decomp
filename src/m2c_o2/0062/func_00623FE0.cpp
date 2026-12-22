// std::basic_stringbuf<char>::str() const (GCC 3.2 libstdc++): in output mode the string is built from
// [_M_out_beg, _M_out_beg + max(_M_out_end - _M_out_beg, _M_string.size())), otherwise _M_string is copied.
// string_c(char *, char *, const alloc_c &) = func_0050A4B4 (the out-of-line basic_string(_InIter, _InIter,
// const allocator &)), string_c(const string_c &) = func_00626FB0 (basic_string copy ctor); both mapped in
// config/cpp_symbols.txt. Placeholder copies of std::allocator<char> / std::basic_string<char>.
namespace std {
struct alloc_c { alloc_c() throw() {} alloc_c(const alloc_c &) throw() {} ~alloc_c() throw() {} };
struct rep_c { unsigned int _M_length; unsigned int _M_capacity; int _M_references; };

struct string_c {
    char *_M_p;
    string_c(const string_c &o);
    string_c(char *beg, char *end, const alloc_c &a = alloc_c());
    rep_c *_M_rep() const { return &((rep_c *)_M_p)[-1]; }
    unsigned int size() const { return _M_rep()->_M_length; }
};

template <class T> inline const T &max(const T &a, const T &b) { if (a < b) return b; return a; }

struct stringbuf_c {
    void *vptr;
    char *_M_buf;
    int _M_buf_size;
    int _M_buf_size_opt;
    bool _M_buf_unified;
    char *_M_in_beg;
    char *_M_in_cur;
    char *_M_in_end;
    char *_M_out_beg;
    char *_M_out_cur;
    char *_M_out_end;
    int _M_mode;
    char pad[0x4C - 0x30];
    string_c _M_string;
};

}

extern "C" std::string_c func_00623FE0(const std::stringbuf_c *sb)
{
    if (sb->_M_mode & 0x10) {
        unsigned int len = sb->_M_string.size();
        if (sb->_M_out_cur > sb->_M_out_beg)
            len = std::max((unsigned int)(sb->_M_out_end - sb->_M_out_beg), len);
        return std::string_c(sb->_M_out_beg, sb->_M_out_beg + len);
    } else
        return sb->_M_string;
}
