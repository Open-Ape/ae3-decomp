// std::basic_stringbuf<char>::_M_stringbuf_init(ios_base::openmode __mode) (GCC 3.2 libstdc++):
//   _M_buf_size = _M_string.size(); _M_buf_size_opt = 512; _M_mode = __mode;
//   if (_M_mode & (ios_base::ate | ios_base::app)) _M_really_sync(0, _M_buf_size); else _M_really_sync(0, 0);
// _M_really_sync is the virtual at vtable offset 0x38. Placeholder copies of the libstdc++ classes.
namespace std {
enum _Ios_Openmode { _M_ios_openmode_end = 1L << 16 };

inline _Ios_Openmode operator&(_Ios_Openmode __a, _Ios_Openmode __b)
{ return _Ios_Openmode(static_cast<int>(__a) & static_cast<int>(__b)); }

inline _Ios_Openmode operator|(_Ios_Openmode __a, _Ios_Openmode __b)
{ return _Ios_Openmode(static_cast<int>(__a) | static_cast<int>(__b)); }

struct ios_base {
    typedef _Ios_Openmode openmode;
    static const openmode app = openmode(0x01);
    static const openmode ate = openmode(0x02);
};

struct rep_c { unsigned int _M_length; unsigned int _M_capacity; int _M_references; };

struct string_c {
    char *_M_p;
    rep_c *_M_rep() const { return &((rep_c *)_M_p)[-1]; }
    unsigned int size() const { return _M_rep()->_M_length; }
};

struct stringbuf_c {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual int _M_really_sync(unsigned int i, unsigned int o);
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
    ios_base::openmode _M_mode;
    char pad[0x4C - 0x30];
    string_c _M_string;
};
}

extern "C" void std_basic_stringbuf_char_M_stringbuf_init(std::stringbuf_c *sb, std::ios_base::openmode mode)
{
    sb->_M_buf_size = sb->_M_string.size();
    sb->_M_buf_size_opt = 512;
    sb->_M_mode = mode;
    if (sb->_M_mode & (std::ios_base::ate | std::ios_base::app))
        sb->_M_really_sync(0, sb->_M_buf_size);
    else
        sb->_M_really_sync(0, 0);
}
