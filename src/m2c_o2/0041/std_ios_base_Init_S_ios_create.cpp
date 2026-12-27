// std::ios_base::Init::_S_ios_create(bool __sync) of GCC 3.2 libstdc++ (ios_init.cc): builds the three
// stdio_filebufs and the four standard streams in place, then ties cin to cout and makes cerr unitbuf.
#pragma interface
typedef unsigned int size_t;

struct __sFILE;
struct _reent {
    int _errno;
    __sFILE *_stdin;
    __sFILE *_stdout;
    __sFILE *_stderr;
};
extern "C" _reent *_impure_ptr;

inline void *operator new(size_t, void *p) throw() { return p; }

namespace std {

typedef int openmode;

struct ostream_c;

struct ios_base {
    int _M_precision;
    int _M_width;
    int _M_flags;
    int _M_rest[(0xAC - 0xC) / 4];
    ostream_c *_M_tie;
    ios_base();
    ~ios_base();
    int flags(int fl)
    {
        int old = _M_flags;
        _M_flags = fl;
        return old;
    }
} __attribute__((aligned(8)));

template <class C> struct streambuf_t;

template <class C> struct ios_t : ios_base {
    streambuf_t<C> *_M_streambuf;
    ios_t() : ios_base() {}
    virtual ~ios_t() {}
    void init(streambuf_t<C> *sb);
    ostream_c *tie(ostream_c *t)
    {
        ostream_c *old = _M_tie;
        _M_tie = t;
        return old;
    }
};

template <class C> struct streambuf_t {
    virtual ~streambuf_t();
};

template <class C> struct stdio_filebuf_t : streambuf_t<C> {
    stdio_filebuf_t(__sFILE *f, openmode mode, int size = 0x400);
    virtual ~stdio_filebuf_t();
};

extern template struct ios_t<char>;
extern template struct streambuf_t<char>;
extern template struct stdio_filebuf_t<char>;

struct ostream_c : virtual ios_t<char> {
    explicit ostream_c(streambuf_t<char> *sb) { this->init(sb); }
    virtual ~ostream_c();
};

struct istream_c : virtual ios_t<char> {
    int _M_gcount;
    explicit istream_c(streambuf_t<char> *sb)
    {
        this->init(sb);
        _M_gcount = 0;
    }
    virtual ~istream_c();
};


}

extern "C" std::ostream_c D_0069E7A8;
extern "C" std::istream_c D_0069E6C8;
extern "C" std::ostream_c D_0069E888;
extern "C" std::ostream_c D_0069E968;
extern "C" std::stdio_filebuf_t<char> D_0069EA48;
extern "C" std::stdio_filebuf_t<char> D_0069EAD0;
extern "C" std::stdio_filebuf_t<char> D_0069EB58;

extern "C" void std_ios_base_Init_S_ios_create(bool sync)
{
    using namespace std;
    size_t out_size = sync ? 0 : 0x400;
    size_t in_size = sync ? 1 : 0x400;

    new (&D_0069EA48) stdio_filebuf_t<char>(_impure_ptr->_stdout, 0x10, out_size);
    new (&D_0069EAD0) stdio_filebuf_t<char>(_impure_ptr->_stdin, 0x8, in_size);
    new (&D_0069EB58) stdio_filebuf_t<char>(_impure_ptr->_stderr, 0x10, out_size);
    new (&D_0069E7A8) ostream_c(&D_0069EA48);
    new (&D_0069E6C8) istream_c(&D_0069EAD0);
    new (&D_0069E888) ostream_c(&D_0069EB58);
    new (&D_0069E968) ostream_c(&D_0069EB58);
    D_0069E6C8.tie(&D_0069E7A8);
    D_0069E888.flags(0x2000);
}
