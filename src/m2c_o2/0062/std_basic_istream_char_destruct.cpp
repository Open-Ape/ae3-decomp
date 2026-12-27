// Minimal GCC 3.2 stream hierarchy. The virtual base supplies the destructor thunks.
#pragma interface
namespace std {
struct ios_base {
    long long _M_data[0x50 / 8];
    ios_base();
    ~ios_base();
};
template<class C> struct streambuf_t;
template<class C> struct ios_t : ios_base {
    streambuf_t<C> *_M_streambuf;
    ios_t() : ios_base() {}
    virtual ~ios_t() {}
};
extern template struct ios_t<char>;
struct istream_c : virtual ios_t<char> {
    int _M_gcount;
    virtual ~istream_c();
};
istream_c::~istream_c() { _M_gcount = 0; }
}
extern "C" void std_basic_istream_char_destruct(std::istream_c *) __attribute__((alias("_ZNSt9istream_cD1Ev")));
extern "C" void std_basic_istream_char_destruct_thunk(std::istream_c *) __attribute__((alias("_ZTv0_n12_NSt9istream_cD1Ev")));
extern "C" void std_basic_istream_char_delete(std::istream_c *) __attribute__((alias("_ZNSt9istream_cD0Ev")));
extern "C" void std_basic_istream_char_delete_thunk(std::istream_c *) __attribute__((alias("_ZTv0_n12_NSt9istream_cD0Ev")));
