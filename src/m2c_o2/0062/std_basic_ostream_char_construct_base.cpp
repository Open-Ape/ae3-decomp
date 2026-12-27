// std::basic_ostream<char>::basic_ostream(__streambuf_type *__sb), base-object constructor (C2), GCC 3.2 libstdc++
#pragma interface
namespace std {

typedef int openmode;

struct locale { void *_M_impl; ~locale() throw(); };

struct ios_base {
    long long _M_data[0x50 / 8];
    ios_base();
    ~ios_base();
};

template <class C> struct streambuf_t;

// basic_ios<char>: polymorphic (virtual destructor only), the non-polymorphic ios_base after the vptr.
template <class C> struct ios_t : ios_base {
    streambuf_t<C> *_M_streambuf;
    ios_t() : ios_base() {}
    virtual ~ios_t() {}
    void init(streambuf_t<C> *sb);
};

struct ostream_c : virtual ios_t<char> {
    explicit ostream_c(streambuf_t<char> *sb);
    virtual ~ostream_c();
};

template <class C> struct streambuf_t {
    C *_M_buf;
    int _M_buf_size;
    int _M_buf_size_opt;
    bool _M_buf_unified;
    C *_M_in_beg;
    C *_M_in_cur;
    C *_M_in_end;
    C *_M_out_beg;
    C *_M_out_cur;
    C *_M_out_end;
    openmode _M_mode;
    locale _M_buf_locale;
    bool _M_buf_locale_init;
    int _M_pback[5];
    virtual ~streambuf_t()
    {
        _M_buf_unified = false;
        _M_buf_size = 0;
        _M_buf_size_opt = 0;
        _M_mode = openmode(0);
        _M_buf_locale_init = false;
    }
};

template <class C> struct string_t {
    C *_M_p;
    ~string_t();
};

template <class C> struct stringbuf_t : streambuf_t<C> {
    string_t<C> _M_string;
    explicit stringbuf_t(openmode mode);
};

struct ostringstream_c : ostream_c {
    stringbuf_t<char> _M_stringbuf;
    explicit ostringstream_c(openmode mode = 0x10);
    ~ostringstream_c();
};

extern template struct ios_t<char>;
extern template struct streambuf_t<char>;
extern template struct string_t<char>;
extern template struct stringbuf_t<char>;

}


namespace std {
ostream_c::ostream_c(streambuf_t<char> *sb)
{
    this->init(sb);
}
}
