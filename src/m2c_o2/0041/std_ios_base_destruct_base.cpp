// std_ios_base_destruct_base: std::ios_base::~ios_base() of libstdc++ (GCC 3.2): runs the erase_event callbacks, frees the
// callback list and the extended word array (unless it is the built-in one), then destroys the stored locale.
namespace std {
class locale {
public:
    locale() throw();
    ~locale() throw();
private:
    void *_M_impl;
};

class ios_base {
public:
    enum event { erase_event, imbue_event, copyfmt_event };
    struct _Callback_list;
    struct _Words {
        void *_M_pword;
        long _M_iword;
    };

    ~ios_base();

protected:
    int _M_precision;
    int _M_width;
    int _M_flags;
    _Callback_list *_M_callbacks;
    _Words _M_local_word[8];
    _Words _M_word_zero;
    _Words *_M_word;
    int _M_word_size;
    locale _M_ios_locale;

    void _M_call_callbacks(event __ev) throw();
    void _M_dispose_callbacks(void);
};

ios_base::~ios_base()
{
    _M_call_callbacks(erase_event);
    _M_dispose_callbacks();
    if (_M_word && _M_word != _M_local_word)
        delete[] _M_word;
}
}
