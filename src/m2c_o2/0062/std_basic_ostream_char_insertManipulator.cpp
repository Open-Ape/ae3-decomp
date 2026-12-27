#include "common.h"

/* basic_ostream::operator<<(basic_ostream &(*pf)(basic_ostream &)) of the game's libstdc++: a sentry guards the
 * call of the manipulator; a std::exception from it sets badbit and is rethrown only when badbit is in exceptions().
 * The sentry destructor is inlined (flush through rdbuf()->pubsync() when unitbuf is set and no exception is in
 * flight).
 * ios_base (IosBase) is not polymorphic and sits at offset 4 inside basic_ios (Ios, which has the vptr), so the
 * flags() conversion from the ostream carries a +4: GCC then builds the address as (vbase offset + this), which
 * gives retail's register choice in the inlined sentry destructor (lw t5,4(sp) ... addu t7,t7,t5). */

namespace std {
bool uncaught_exception() throw();
class exception {
public:
    virtual ~exception() throw();
};
}

enum _Ios_Fmtflags { _M_ios_fmtflags_end = 1L << 16 };
inline _Ios_Fmtflags operator&(_Ios_Fmtflags __a, _Ios_Fmtflags __b)
{
    return _Ios_Fmtflags(static_cast<int>(__a) & static_cast<int>(__b));
}
enum _Ios_Iostate { _M_ios_iostate_end = 1L << 16 };
inline _Ios_Iostate operator&(_Ios_Iostate __a, _Ios_Iostate __b)
{
    return _Ios_Iostate(static_cast<int>(__a) & static_cast<int>(__b));
}
inline _Ios_Iostate operator|(_Ios_Iostate __a, _Ios_Iostate __b)
{
    return _Ios_Iostate(static_cast<int>(__a) | static_cast<int>(__b));
}

struct Streambuf {
    virtual ~Streambuf();
    virtual void imbue();
    virtual void setbuf();
    virtual void seekoff();
    virtual void seekpos();
    virtual s32 sync();
    s32 pubsync() { return sync(); }
};

struct IosBase {
    typedef _Ios_Fmtflags fmtflags;
    typedef _Ios_Iostate iostate;
    static const fmtflags unitbuf = fmtflags(0x2000);
    static const iostate badbit = iostate(1);

    u8 pad0[0xC];
    fmtflags _M_flags; /* 0xC (0x10 in Ios) */
    u8 pad10[0xB8 - 0x10];

    fmtflags flags() const { return _M_flags; }
};

struct Ios : IosBase {
    virtual ~Ios();
    iostate _M_exception;        /* 0xBC */
    Streambuf *_M_streambuf;     /* 0xC0 */
    iostate _M_streambuf_state;  /* 0xC4 */

    iostate exceptions() const { return _M_exception; }
    Streambuf *rdbuf() const { return _M_streambuf; }
    iostate rdstate() const { return _M_streambuf_state; }
    void clear(iostate state);
    void setstate(iostate state) { this->clear(this->rdstate() | state); }
};

struct Ostream : virtual Ios {
};

struct Sentry {
    bool _M_ok;
    Ostream &_M_os;

    Sentry(Ostream &os);
    ~Sentry()
    {
        if (_M_os.flags() & IosBase::unitbuf && !std::uncaught_exception()) {
            if (_M_os.rdbuf() && _M_os.rdbuf()->pubsync() == -1)
                _M_os.setstate(IosBase::badbit);
        }
    }
    operator bool() { return _M_ok; }
};

/* Runs a manipulator such as ends on an output stream; iop_loadModule uses it to end each module argument. */
extern "C" Ostream *std_basic_ostream_char_insertManipulator(Ostream *self, Ostream &(*__pf)(Ostream &))
{
    Sentry __cerb(*self);
    if (__cerb) {
        try {
            __pf(*self);
        } catch (std::exception &__fail) {
            self->setstate(IosBase::badbit);
            if ((self->exceptions() & IosBase::badbit) != 0)
                throw;
        }
    }
    return self;
}
