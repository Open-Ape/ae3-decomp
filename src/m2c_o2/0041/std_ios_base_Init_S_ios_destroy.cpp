// std::ios_base::Init::_S_ios_destroy() of the GCC 3.2 libstdc++ (ios_init.cc): writes out what cout, cerr and clog still hold
// and destroys the buffers of cout, cin and cerr without freeing them. The buffers are basic_filebuf<char>, whose destructor
// (close(), then the inlined ~basic_streambuf and the out-of-line ~locale) is inlined, with a landing pad per object for
// close() throwing.
#pragma interface
namespace std {

typedef int openmode;

struct locale { void *_M_impl; ~locale() throw(); };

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

template <class C> struct filebuf_t : streambuf_t<C> {
    int _M_pad[13];
    char _M_pad2[5];
    bool _M_last_overflowed;
    filebuf_t<C> *close();
    virtual ~filebuf_t()
    {
        this->close();
        _M_last_overflowed = false;
    }
};

template <class C> struct char_traits;
template <class C, class T> struct basic_ostream {
    int _M_pad[56];
    basic_ostream &flush();
};
typedef basic_ostream<char, char_traits<char> > ostream;

extern template struct streambuf_t<char>;
extern template struct filebuf_t<char>;
extern template struct basic_ostream<char, char_traits<char> >;

extern ostream cout;
extern ostream cerr;
extern ostream clog;
extern filebuf_t<char> buf_cout;
extern filebuf_t<char> buf_cin;
extern filebuf_t<char> buf_cerr;

}

extern "C" void std_ios_base_Init_S_ios_destroy()
{
    std::cout.flush();
    std::cerr.flush();
    std::clog.flush();
    std::buf_cout.~filebuf_t();
    std::buf_cin.~filebuf_t();
    std::buf_cerr.~filebuf_t();
}
