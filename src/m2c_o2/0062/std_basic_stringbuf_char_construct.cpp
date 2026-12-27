// std::basic_stringbuf<char>::basic_stringbuf(ios_base::openmode) (GCC 3.2 libstdc++):
//   : basic_streambuf(), _M_string() { _M_stringbuf_init(__mode); }
// basic_streambuf() = std_basic_streambuf_char_construct_base (out of line), _M_stringbuf_init = std_basic_stringbuf_char_M_stringbuf_init, _Rep::_M_dispose =
// string_Rep_M_dispose; the landing pad runs ~basic_string and the inline ~basic_streambuf. Placeholder copies.
namespace std {
struct locale { void *_M_impl; ~locale(); };

struct alloc_c { alloc_c() throw() {} ~alloc_c() throw() {} };

struct rep_c {
    unsigned int _M_length;
    unsigned int _M_capacity;
    int _M_references;
    char *_M_refdata() throw() { return (char *)(this + 1); }
    char *_M_refcopy() throw() { _M_references += 1; return _M_refdata(); }
    void _M_dispose(const alloc_c &a);
};
}

extern "C" std::rep_c D_00772900;

namespace std {
struct string_c {
    char *_M_p;
    rep_c *_M_rep() const { return &((rep_c *)_M_p)[-1]; }
    string_c() : _M_p(D_00772900._M_refcopy()) {}
    ~string_c() { _M_rep()->_M_dispose(alloc_c()); }
};

struct streambuf_c {
    char *_M_buf;
    unsigned int _M_buf_size;
    unsigned int _M_buf_size_opt;
    bool _M_buf_unified;
    char *_M_in_beg;
    char *_M_in_cur;
    char *_M_in_end;
    char *_M_out_beg;
    char *_M_out_cur;
    char *_M_out_end;
    int _M_mode;
    locale _M_buf_locale;
    bool _M_buf_locale_init;
    char pad[0x4C - 0x38];
    streambuf_c();
    virtual void key();
    virtual ~streambuf_c()
    {
        _M_buf_unified = false;
        _M_buf_size = 0;
        _M_buf_size_opt = 0;
        _M_mode = 0;
        _M_buf_locale_init = false;
    }
};

struct stringbuf_c : streambuf_c {
    string_c _M_string;
    stringbuf_c(int mode);
    virtual void key();
    void _M_stringbuf_init(int mode);
};
}

std::stringbuf_c::stringbuf_c(int mode) : streambuf_c(), _M_string()
{
    _M_stringbuf_init(mode);
}
