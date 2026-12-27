// std::ostream::flush() (GCC 3.2 libstdc++ shape, no catch clause):
// std_basic_ostream_char_sentry_construct = sentry::sentry(ostream &), std_basic_ostream_char_sentry_destruct = sentry::~sentry(),
// std_basic_ios_char_clear = basic_ios::clear(iostate); rdbuf()->pubsync() is streambuf vtable slot 6 (sync).
struct streambuf {
    virtual ~streambuf();
    virtual void imbue();
    virtual void setbuf();
    virtual void seekoff();
    virtual void seekpos();
    virtual int sync();
    int pubsync() { return sync(); }
};

struct ios;
extern "C" void std_basic_ios_char_clear(ios *self, int state);

struct ios {
    char _pad[0xC0];
    streambuf *_M_streambuf;
    int _M_streambuf_state;
    streambuf *rdbuf() const { return _M_streambuf; }
    int rdstate() const { return _M_streambuf_state; }
    void clear(int state) { std_basic_ios_char_clear(this, state); }
    void setstate(int state) { clear(rdstate() | state); }
};

struct ostream;
struct sentry;
extern "C" void std_basic_ostream_char_sentry_construct(sentry *self, ostream *os);
extern "C" void std_basic_ostream_char_sentry_destruct(sentry *self);

struct sentry {
    bool _M_ok;
    ostream *_M_os;
    explicit sentry(ostream &os) { std_basic_ostream_char_sentry_construct(this, &os); }
    ~sentry() { std_basic_ostream_char_sentry_destruct(this); }
    operator bool() { return _M_ok; }
};

struct ostream : virtual ios {
    ostream &flush();
};

inline ostream &ostream::flush() {
    sentry __cerb(*this);
    if (__cerb) {
        if (this->rdbuf() && this->rdbuf()->pubsync() == -1)
            this->setstate(1);
    }
    return *this;
}

extern "C" ostream *std_basic_ostream_char_flush(ostream *self) {
    return &self->flush();
}
