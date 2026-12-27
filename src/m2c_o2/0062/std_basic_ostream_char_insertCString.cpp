// operator<<(basic_ostream<char> &, const char *) (GCC 3.2 libstdc++ shape): sentry, pad to width() through an
// alloca buffer, write, width(0); a std::exception caught inside sets badbit and is rethrown when exceptions()
// asks for it. std_basic_ostream_char_sentry_construct / std_basic_ostream_char_sentry_destruct = sentry ctor / dtor, std_basic_ios_char_widen = basic_ios::widen,
// std_basic_ios_char_clear = basic_ios::clear, std_pad_char_S_pad = __pad<char>::_S_pad, std_basic_ostream_char_write = basic_ostream::write.
typedef unsigned int size_t;
typedef int streamsize;
enum _Ios_Iostate { _M_ios_iostate_end = 1L << 16 };
inline _Ios_Iostate operator&(_Ios_Iostate a, _Ios_Iostate b) { return _Ios_Iostate(static_cast<int>(a) & static_cast<int>(b)); }
inline _Ios_Iostate operator|(_Ios_Iostate a, _Ios_Iostate b) { return _Ios_Iostate(static_cast<int>(a) | static_cast<int>(b)); }
typedef _Ios_Iostate iostate;
static const iostate badbit = iostate(1);

namespace std {
struct exception {
    virtual ~exception() throw();
};
}

struct basic_ostream;
struct basic_ios;

extern "C" {
size_t strlen(const char *) throw();
char std_basic_ios_char_widen(basic_ios *self, char c);
void std_basic_ios_char_clear(basic_ios *self, int state);
}

struct ios_head {
    virtual ~ios_head();
    int f4;
};

struct ios_base {
    streamsize _M_precision;
    streamsize _M_width;
    int _M_flags;
    char pad[0xA0];
    streamsize width() const { return _M_width; }
    streamsize width(streamsize w)
    {
        streamsize old = _M_width;
        _M_width = w;
        return old;
    }
};

extern "C" void std_pad_char_S_pad(ios_base &io, char fill, char *news, const char *olds, streamsize newlen,
                              streamsize oldlen, bool num);

struct basic_ios : ios_head, ios_base {
    basic_ostream *_M_tie;
    char _M_fill;
    bool _M_fill_init;
    iostate _M_exception;
    void *_M_streambuf;
    iostate _M_streambuf_state;
    void *_M_ctype;

    iostate rdstate() const { return _M_streambuf_state; }
    void clear(iostate s) { std_basic_ios_char_clear(this, s); }
    void setstate(iostate s) { clear(rdstate() | s); }
    iostate exceptions() const { return _M_exception; }
    char widen(char c) { return std_basic_ios_char_widen(this, c); }
    char fill()
    {
        if (!_M_fill_init) {
            _M_fill = widen(' ');
            _M_fill_init = true;
        }
        return _M_fill;
    }
};

extern "C" basic_ostream &std_basic_ostream_char_write(basic_ostream *self, const char *s, streamsize n);

struct basic_ostream : virtual basic_ios {
    struct sentry;
    basic_ostream &write(const char *s, streamsize n) { return std_basic_ostream_char_write(this, s, n); }
};

extern "C" {
void std_basic_ostream_char_sentry_construct(basic_ostream::sentry *self, basic_ostream &os);
void std_basic_ostream_char_sentry_destruct(basic_ostream::sentry *self);
}

struct basic_ostream::sentry {
    bool _M_ok;
    basic_ostream *_M_os;
    sentry(basic_ostream &os) { std_basic_ostream_char_sentry_construct(this, os); }
    ~sentry() { std_basic_ostream_char_sentry_destruct(this); }
    operator bool() { return _M_ok; }
};

static inline void __pad(basic_ostream &io, char fill, char *news, const char *olds, streamsize newlen, streamsize oldlen,
                         bool num)
{
    std_pad_char_S_pad(io, fill, news, olds, newlen, oldlen, num);
}

extern "C" basic_ostream &std_basic_ostream_char_insertCString(basic_ostream &__out, const char *__s)
{
    basic_ostream::sentry __cerb(__out);
    if (__cerb) {
        try {
            streamsize __w = __out.width();
            char *__pads = static_cast<char *>(__builtin_alloca(__w));
            streamsize __len = static_cast<streamsize>(strlen(__s));
            if (__w > __len) {
                __pad(__out, __out.fill(), __pads, __s, __w, __len, false);
                __s = __pads;
                __len = __w;
            }
            __out.write(__s, __len);
            __out.width(0);
        } catch (std::exception &__fail) {
            __out.setstate(badbit);
            if ((__out.exceptions() & badbit) != 0)
                throw;
        }
    }
    return __out;
}
