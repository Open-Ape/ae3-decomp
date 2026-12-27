// std::basic_ostringstream<char>::~basic_ostringstream(), the complete-object destructor (D1, mapped as
// _ZNSt15ostringstream_cD1Ev) of GCC 3.2 libstdc++: an empty body, then the stringbuf member (its string,
// then the inlined ~basic_streambuf and ~locale), basic_ostream (D2 with the VTT) and the virtual base
// basic_ios (inlined, then ~ios_base).
// basic_ostream<char>::~basic_ostream() is defined first (D2 = std_basic_ostream_char_destruct_base, which it matches): compiled
// earlier in the same unit, g++ knows it cannot throw, so like retail the destructor has only the one landing
// pad for ~basic_string (with an extern declaration it gets a second one for ~basic_ostream).
// The 0x110-byte D1 includes its landing pad and ends at the virtual thunk at 0x006269C8.
/* GCC 3.2 libstdc++ ostringstream pieces shared with the constructor/destructor next to this file */
// Minimal placeholder copies of the GCC 3.2 libstdc++ stream classes used by std::ostringstream<char>
// (std_ostringstream_construct = complete-object constructor C1, std_ostringstream_destruct = complete-object destructor D1).
// ios_base and locale keep their real names and declarations (~locale() is throw() as in libstdc++).
// basic_ios<char>, basic_streambuf<char>, basic_stringbuf<char> and basic_string<char> are placeholder
// templates whose char instances are declared `extern template`, as libstdc++ does, so their vtables are
// not emitted here. basic_ostream<char> and basic_ostringstream<char> are plain placeholder classes;
// `#pragma interface` keeps their vtables / VTT out of these objects too (the library has them once).
// Out-of-line members, vtables and the VTT are mapped to their retail addresses in
// config/cpp_symbols.txt.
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
ostream_c::~ostream_c() {}

ostringstream_c::~ostringstream_c() {}
}
